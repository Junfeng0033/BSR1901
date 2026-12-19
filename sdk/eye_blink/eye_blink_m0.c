#include "eye_blink_m0.h"
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* ===================== Q12 正弦表（128 点，覆盖 0 ~ 2PI） =====================
 * 值 = round(sin(angle) * 4096)，用于替代 Cortex-M0 上昂贵的 sin/cos/浮点运算。
 * 索引 = angle * 128 / (2PI)；上半圆索引 0~64 对应 0 ~ PI。
 */
static const int16_t sin_q12[SIN_LUT_LEN] = {
    0,   201,  401,  601,  799,  995,  1189, 1380, 1567, 1751, 1931, 2106, 2276, 2440, 2598, 2751,
    2896, 3035, 3166, 3290, 3406, 3513, 3612, 3703, 3784, 3857, 3920, 3973, 4017, 4052, 4076, 4091,
    4096, 4091, 4076, 4052, 4017, 3973, 3920, 3857, 3784, 3703, 3612, 3513, 3406, 3290, 3166, 3035,
    2896, 2751, 2598, 2440, 2276, 2106, 1931, 1751, 1567, 1380, 1189, 995,  799,  601,  401,  201,
    0,   -201, -401, -601, -799, -995, -1189, -1380, -1567, -1751, -1931, -2106, -2276, -2440, -2598, -2751,
    -2896, -3035, -3166, -3290, -3406, -3513, -3612, -3703, -3784, -3857, -3920, -3973, -4017, -4052, -4076, -4091,
    -4096, -4091, -4076, -4052, -4017, -3973, -3920, -3857, -3784, -3703, -3612, -3513, -3406, -3290, -3166, -3035,
    -2896, -2751, -2598, -2440, -2276, -2106, -1931, -1751, -1567, -1380, -1189, -995, -799, -601, -401, -201
};

/* ===================== Xorshift32 随机数（全整数，M0 友好） ===================== */
static uint32_t xorshift_state = 123456789U;

uint32_t fast_rand(void) {
    xorshift_state ^= xorshift_state << 13;
    xorshift_state ^= xorshift_state >> 17;
    xorshift_state ^= xorshift_state << 5;
    return xorshift_state;
}

uint32_t random_range(uint32_t min, uint32_t max) {
    if (min >= max) return min;
    return min + (fast_rand() % (max - min + 1));   /* 区间 [min, max]，对应 Python randint */
}

/* 有符号整数区间随机，用于抖动目标值 */
static int16_t rand_range_i(int16_t min, int16_t max) {
    if (min >= max) return min;
    return (int16_t)(min + (int16_t)(fast_rand() % (uint32_t)(max - min + 1)));
}

/* 概率判定：prob 的单位是 1/256（Q8），返回 true 的概率为 prob/256 */
static bool prob_q8(uint8_t prob) {
    return ((uint8_t)(fast_rand() >> 24)) < prob;
}

/* Q12 除以除数后四舍五入到整数（保留符号），用于微颤幅值缩放 */
static int16_t q12_div_round(int32_t v, int32_t divisor) {
    if (v >= 0) return (int16_t)((v + divisor / 2) / divisor);
    return (int16_t)(-((-v + divisor / 2) / divisor));
}

/* ===================== 眨眼类型选择（与 Python _pick_blink_type 概率一致） ===================== */
static uint8_t pick_blink_type(EyeBlink_t *eye) {
    uint8_t r = (uint8_t)(fast_rand() >> 24);   /* 0 ~ 255 */
    if (eye->focusLevelQ8 < 77U) {              /* focus_level < 0.3 */
        if (r < 128U)  return BLINK_SLOW;       /* 0.5 */
        if (r < 205U)  return BLINK_NATURAL;    /* 0.3 */
        return BLINK_QUICK;                     /* 0.2 */
    } else {
        if (r < 179U)  return BLINK_NATURAL;    /* 0.7 */
        if (r < 230U)  return BLINK_QUICK;      /* 0.2 */
        return BLINK_SLOW;                      /* 0.1 */
    }
}

/* ===================== 下次眨眼间隔（与 Python _get_interval 一致，全定点整数运算） ===================== */
static uint32_t get_interval(EyeBlink_t *eye) {
    /* focus_factor = 1.0 - focus_level * 0.5   (Q8) */
    uint32_t ff = (uint32_t)Q8_ONE - ((uint32_t)eye->focusLevelQ8 >> 1);
    /* cluster_factor = 1.0 + consecutive_blinks * 0.5   (Q8) */
    uint32_t cf = (eye->consecutiveBlinks > 0U) ? (uint32_t)Q8_ONE + eye->consecutiveBlinks * 128U
                                                : (uint32_t)Q8_ONE;
    uint32_t mn = (BASE_INTERVAL_MIN * ff) >> 8;
    mn = (mn * cf) >> 8;
    uint32_t mx = (BASE_INTERVAL_MAX * ff) >> 8;
    mx = (mx * cf) >> 8;
    return random_range(mn, mx);
}

/* ===================== 状态机初始化（与 Python __init__ 一致） ===================== */
void blink_init(EyeBlink_t *eye) {
    eye->state = NOBLINK;
    eye->startTime = 0;
    eye->duration = 0;
    eye->lastBlinkTime = 0;
    eye->nextBlinkInterval = INITIAL_BLINK_INTERVAL;   /* Python 初始 800000 us */
    eye->blinkType = BLINK_NATURAL;
    eye->consecutiveBlinks = 0;
    eye->maxConsecutive = MAX_CONSECUTIVE;
    eye->focusLevelQ8 = Q8_ONE / 2;                    /* 0.5 */
    eye->focusChangeTime = 0;
    eye->focusDuration = 0;                            /* 首次 update(>0us) 时立即随机化 focus，与 Python 一致 */
    eye->closeDurationMin = CLOSE_DURATION_MIN;        /* 80000 ~ 150000 */
    eye->closeDurationMax = CLOSE_DURATION_MAX;
    eye->openDurationMin = OPEN_DURATION_MIN;          /* 120000 ~ 250000 */
    eye->openDurationMax = OPEN_DURATION_MAX;
}

/* ===================== 状态机更新（与 Python update() 一致） ===================== */
void blink_update(EyeBlink_t *eye, uint32_t currentTimeUs) {
    /* 专注度随时间漂移：Python random.uniform(0.2, 0.9)，持续 10~30 秒 */
    if (currentTimeUs - eye->focusChangeTime > eye->focusDuration) {
        eye->focusLevelQ8 = (uint8_t)random_range(51U, 230U);   /* 0.2 ~ 0.9 (Q8) */
        eye->focusChangeTime = currentTimeUs;
        eye->focusDuration = random_range(FOCUS_DURATION_MIN, FOCUS_DURATION_MAX);
    }

    switch (eye->state) {
    case NOBLINK:
        if (currentTimeUs - eye->lastBlinkTime >= eye->nextBlinkInterval) {
            eye->state = ENBLINK;
            eye->startTime = currentTimeUs;
            eye->blinkType = pick_blink_type(eye);
            eye->duration = random_range(eye->closeDurationMin, eye->closeDurationMax);
        }
        break;

    case ENBLINK:   /* 合眼中 */
        if (currentTimeUs - eye->startTime >= eye->duration) {
            eye->state = DEBLINK;
            eye->startTime = currentTimeUs;
            eye->duration = random_range(eye->openDurationMin, eye->openDurationMax);
        }
        break;

    case DEBLINK:   /* 睁眼中 */
        if (currentTimeUs - eye->startTime >= eye->duration) {
            eye->state = NOBLINK;
            eye->lastBlinkTime = currentTimeUs;
            eye->consecutiveBlinks++;
            if ((eye->consecutiveBlinks < eye->maxConsecutive) && prob_q8(CONSECUTIVE_PROB_Q8)) {
                /* 连续眨眼：短间隔 300000 ~ 1000000 us，概率 0.3 */
                eye->nextBlinkInterval = random_range(SHORT_INTERVAL_MIN, SHORT_INTERVAL_MAX);
            } else {
                eye->consecutiveBlinks = 0;
                eye->nextBlinkInterval = get_interval(eye);
            }
        }
        break;
    }
}

/* ===================== 正弦缓动：eased = (1 - cos(PI * t)) / 2，全定点整数 =====================
 * cos(PI * t) = sin(PI/2 - PI * t)；LUT 索引 = 32 - t*64 (mod 128)
 * 返回值 Q12，范围 0 ~ 4096
 */
static uint16_t ease_q12(uint32_t elapsed, uint32_t duration) {
    /* eased = (1 - cos(PI * t)) / 2，t = elapsed / duration in [0, 1]
     * cos(PI * t) = sin(PI/2 - PI * t)；表索引 real = 32 - 64*t，范围 [-32, 32]
     * 对相邻两点做线性插值，纯整数运算，与浮点 sin 曲线偏差 < 2 个阈值单位
     * 前提：duration < ~262000（本项目所有时长常量远小于此，int32 不会溢出）
     */
    int32_t num = (int32_t)((uint32_t)32 * duration) - (int32_t)(elapsed * 64U);   /* (32 - 64t) * duration */
    int32_t idx = num / (int32_t)duration;            /* C 除法向零截断 */
    int32_t rem = num % (int32_t)duration;
    if (rem < 0) { rem += (int32_t)duration; idx -= 1; }   /* 规约到 floor，rem in [0, duration) */
    int32_t i0 = ((idx % (int32_t)SIN_LUT_LEN) + (int32_t)SIN_LUT_LEN) % (int32_t)SIN_LUT_LEN;
    int32_t i1 = (i0 + 1) % (int32_t)SIN_LUT_LEN;
    int32_t s0 = sin_q12[i0];
    int32_t s1 = sin_q12[i1];
    int32_t si = s0 + ((s1 - s0) * rem) / (int32_t)duration;   /* 线性插值，Q12 */
    return (uint16_t)(((uint32_t)Q12_ONE - (uint32_t)si) / 2U);
}

/* ===================== 上睑阈值（与 Python get_upper_threshold 一致） ===================== */
uint8_t blink_get_upper_threshold(EyeBlink_t *eye, uint32_t currentTimeUs) {
    if (eye->state == NOBLINK) return 0;
    uint32_t elapsed = currentTimeUs - eye->startTime;
    if (elapsed >= eye->duration) {
        return (eye->state == ENBLINK) ? THRESHOLD_MAX : 0;
    }
    if (eye->duration == 0U) {
        return (eye->state == ENBLINK) ? THRESHOLD_MAX : 0;
    }
    uint16_t eased = ease_q12(elapsed, eye->duration);   /* 0 ~ 4096 */
    if (eye->state == ENBLINK) {                         /* 合眼：0 -> 254 */
        return (uint8_t)((uint32_t)THRESHOLD_MAX * eased / Q12_ONE);
    } else {                                             /* 睁眼：254 -> 0 */
        return (uint8_t)((uint32_t)THRESHOLD_MAX * ((uint32_t)Q12_ONE - eased) / Q12_ONE);
    }
}

/* ===================== 下睑阈值（与 Python get_lower_threshold 一致：上睑的 35%） ===================== */
uint8_t blink_get_lower_threshold(EyeBlink_t *eye, uint32_t currentTimeUs) {
    uint8_t uT = blink_get_upper_threshold(eye, currentTimeUs);
    return (uint8_t)((uint32_t)uT * 35U / 100U);
}

bool blink_is_blinking(EyeBlink_t *eye) {
    return eye->state != NOBLINK;
}

/* ===================== 眼睑基准曲线预计算 =====================
 * x[i] = cx - EYE_W/2 - LID_EXTEND + (EYE_W + 2*LID_EXTEND) * i / LID_STEPS   (Python 等式)
 * y_base = cy +/- (EYE_H/2) * sin(PI * i / LID_STEPS)
 * pull   = sin(PI * i / LID_STEPS)                                          (中心下拉因子)
 */
static int16_t lid_x[LID_STEPS + 1];
static int16_t lid_upper_y[LID_STEPS + 1];
static int16_t lid_lower_y[LID_STEPS + 1];
static int16_t lid_pull_q12[LID_STEPS + 1];   /* sin(PI * i / steps)，恒 >= 0 */

void eye_geom_init(void) {
    for (uint32_t i = 0; i <= LID_STEPS; i++) {
        uint32_t idx = (i * (SIN_LUT_LEN / 2U)) / LID_STEPS;   /* 0 ~ 64，对应 0 ~ PI */
        int16_t s = sin_q12[idx];
        int32_t x = (int32_t)EYE_CENTER_X - (int32_t)EYE_W / 2 - (int32_t)LID_EXTEND
                    + (((int32_t)EYE_W + 2 * (int32_t)LID_EXTEND) * (int32_t)i) / (int32_t)LID_STEPS;
        lid_x[i] = (int16_t)x;
        lid_pull_q12[i] = s;
        lid_upper_y[i] = (int16_t)((int32_t)EYE_CENTER_Y - ((int32_t)EYE_HALF_H * s) / Q12_ONE);
        lid_lower_y[i] = (int16_t)((int32_t)EYE_CENTER_Y + ((int32_t)EYE_HALF_H * s) / Q12_ONE);
    }
}

/* ===================== 眼球抖动（Python：随机游走 + 正弦微颤 + 眨眼上翻，全整数） ===================== */
/* Q8 定点累积的当前抖动（避免整数截断导致微小差值永远不动） */
static int32_t s_cur_jx_q8 = 0, s_cur_jy_q8 = 0;
static int16_t s_target_jx = 0, s_target_jy = 0;
static uint32_t s_jitter_change_time = 0;

static void update_jitter(uint32_t current_us) {
    /* 每 1~3 秒切换一次目标，Python: uniform(-8, 8) / uniform(-5, 5) */
    if (current_us - s_jitter_change_time > random_range(JITTER_INTERVAL_MIN, JITTER_INTERVAL_MAX)) {
        s_target_jx = rand_range_i(-8, 8);
        s_target_jy = rand_range_i(-5, 5);
        s_jitter_change_time = current_us;
    }
    /* 平滑插值：cur += (target - cur) * 0.05  ->  * 5 / 100（Q8 定点） */
    s_cur_jx_q8 += (((int32_t)s_target_jx << 8) - s_cur_jx_q8) * 5 / 100;
    s_cur_jy_q8 += (((int32_t)s_target_jy << 8) - s_cur_jy_q8) * 5 / 100;
}


/* ===================== 绘图主体（与 Python BlinkSimulator.update_simulation 逐段一致） ===================== */
void drawEye(int eyeIndex, uint16_t iScale, int16_t eyeX, int16_t eyeY,
             uint8_t upperThreshold, uint8_t lowerThreshold, uint32_t current_us)
{
    (void)eyeIndex; (void)iScale; (void)eyeX; (void)eyeY;

    update_jitter(current_us);

    /* 连续微颤：tremor_x = sin(t/80000)*0.8，tremor_y = cos(t/60000)*0.5（四舍五入到像素） */
    int16_t tremor_x = q12_div_round((int32_t)sin_q12[(current_us / 80000U) % SIN_LUT_LEN], 5120);   /* *0.8 */
    int16_t tremor_y = q12_div_round((int32_t)sin_q12[((current_us / 60000U) % SIN_LUT_LEN + (SIN_LUT_LEN / 4U)) % SIN_LUT_LEN], 8192);  /* cos *0.5 */

    /* 眨眼时眼球微向上翻（Bell 现象）：upperThreshold > 0 等价于 is_blinking() */
    int16_t blink_lift = (upperThreshold > 0) ? -2 : 0;

    int16_t iris_cx = (int16_t)(EYE_CENTER_X + (s_cur_jx_q8 >> 8) + tremor_x);
    int16_t iris_cy = (int16_t)(EYE_CENTER_Y + 2 + (s_cur_jy_q8 >> 8) + tremor_y + blink_lift);

    /* 1. 背景 + 巩膜（Python: 椭圆 #f5f5ff） */
    LCD_ClearScreen(COL_WHITE);
    LCD_FillEllipse(EYE_CENTER_X, EYE_CENTER_Y, (int16_t)(EYE_W / 2), (int16_t)(EYE_H / 2), COL_SCLERA);

    /* 2. 虹膜 + 瞳孔（Python: 中心 (cx, cy+2)，半径 62/42） */
    LCD_FillEllipse(iris_cx, iris_cy, IRIS_RADIUS, IRIS_RADIUS, COL_IRIS);
    LCD_DrawEllipseOutline(iris_cx, iris_cy, IRIS_RADIUS, IRIS_RADIUS, COL_IRIS_OUT, 1);
    LCD_FillEllipse(iris_cx, iris_cy, PUPIL_RADIUS, PUPIL_RADIUS, COL_PUPIL);

    /* 3. 高光（与 Python create_oval 矩形的外接圆中心一致） */
    LCD_FillCircle(iris_cx + 25, iris_cy - 25, 20, COL_WHITE);
    LCD_FillCircle(iris_cx + 47, iris_cy, 5, COL_WHITE);
    LCD_FillCircle(iris_cx + 38, iris_cy + 15, 3, COL_WHITE);
    LCD_FillCircle(iris_cx - 18, iris_cy + 21, 7, COL_WHITE);

    /* 4. 眼睑位移 */
    int16_t u_offset = (int16_t)((uint32_t)upperThreshold * UPPER_MOVE_RANGE / THRESHOLD_MAX);
    int16_t l_offset = (int16_t)((uint32_t)lowerThreshold * LOWER_MOVE_RANGE / THRESHOLD_MAX);

    /* 5. 上眼睑多边形：基准曲线 + 中心下拉（center_pull * 1.2，眼角不动） */
    static int16_t lid_buf[2 * (LID_STEPS + 1) + 4];
    uint16_t ptr = 0;
    for (uint32_t i = 0; i <= LID_STEPS; i++) {
        int32_t pull = ((int32_t)u_offset * lid_pull_q12[i]) / Q12_ONE;   /* u_offset * sin(PI*i/steps) */
        pull = pull * 6 / 5;                                              /* * 1.2 */
        lid_buf[ptr++] = lid_x[i];
        lid_buf[ptr++] = (int16_t)(lid_upper_y[i] + pull);
    }
    /* 封口点（与 Python 顺序完全一致） */
    lid_buf[ptr++] = (int16_t)(EYE_CENTER_X + EYE_W / 2 + LID_EXTEND);
    lid_buf[ptr++] = (int16_t)(EYE_CENTER_Y - EYE_HALF_H - 50);
    lid_buf[ptr++] = (int16_t)(EYE_CENTER_X - EYE_W / 2 - LID_EXTEND);
    lid_buf[ptr++] = (int16_t)(EYE_CENTER_Y - EYE_HALF_H - 50);
    LCD_FillPolygon(lid_buf, ptr / 2, COL_SKIN);

    /* 6. 下眼睑多边形（i 从 steps 递减到 0，与 Python 完全一致） */
    ptr = 0;
    for (int32_t i = (int32_t)LID_STEPS; i >= 0; i--) {
        int32_t pull = ((int32_t)l_offset * lid_pull_q12[i]) / Q12_ONE;
        pull = pull * 6 / 5;
        lid_buf[ptr++] = lid_x[i];
        lid_buf[ptr++] = (int16_t)(lid_lower_y[i] - pull);
    }
    lid_buf[ptr++] = (int16_t)(EYE_CENTER_X - EYE_W / 2 - LID_EXTEND);
    lid_buf[ptr++] = (int16_t)(EYE_CENTER_Y + EYE_HALF_H + 50);
    lid_buf[ptr++] = (int16_t)(EYE_CENTER_X + EYE_W / 2 + LID_EXTEND);
    lid_buf[ptr++] = (int16_t)(EYE_CENTER_Y + EYE_HALF_H + 50);
    LCD_FillPolygon(lid_buf, ptr / 2, COL_SKIN);
}

/* ===================== 帧更新 ===================== */
void updateEye(EyeBlink_t *eye, uint32_t currentTimeUs) {
    uint8_t uT = blink_get_upper_threshold(eye, currentTimeUs);
    uint8_t lT = blink_get_lower_threshold(eye, currentTimeUs);
    drawEye(0, 512, EYE_CENTER_X, EYE_CENTER_Y, uT, lT, currentTimeUs);
}

void frame(EyeBlink_t *eye, uint32_t currentTimeUs) {
    blink_update(eye, currentTimeUs);
    updateEye(eye, currentTimeUs);
}

void loop(EyeBlink_t *eye, uint32_t *simulated_time_us, uint32_t step_us) {
    frame(eye, *simulated_time_us);
    *simulated_time_us += step_us;   /* Python after(16ms)，建议 step_us = 16000 */
}

/* ===================== 宿主验证入口（模拟 5 秒，按 16ms 帧打印状态） ===================== */
int eye_blink_main(void) {
    EyeBlink_t myEye;
    blink_init(&myEye);
    eye_geom_init();
    uint32_t simulated_time_us = 0;
    const uint32_t loop_step_us = 16000U;
    int total_simulated_seconds = 5;
    int frame_count = 0;

    printf("--- Cortex-M0 眨眼仿真（与 eye_blink_sim.py 效果一致）---\n");
    printf("初始状态: NOBLINK, 首次眨眼间隔 800000 us\n");
    while (simulated_time_us < (uint32_t)total_simulated_seconds * 1000000U) {
        frame_count++;
        loop(&myEye, &simulated_time_us, loop_step_us);
        if (frame_count % 10 == 0) {
            uint8_t uT = blink_get_upper_threshold(&myEye, simulated_time_us);
            uint8_t lT = blink_get_lower_threshold(&myEye, simulated_time_us);
            const char *state_str = "NOBLINK";
            if (myEye.state == ENBLINK) state_str = "CLOSING";
            if (myEye.state == DEBLINK) state_str = "OPENING";
            printf("[%7lu us] state=%-8s uT=%3lu lT=%3lu\n",
                   (unsigned long)simulated_time_us, state_str,
                   (unsigned long)uT, (unsigned long)lT);
        }
    }
    printf("模拟完成，总帧数: %d\n", frame_count);
    return 0;
}


