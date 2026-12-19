#ifndef EYE_BLINK_M0_H
#define EYE_BLINK_M0_H

#include <stdint.h>
#include <stdbool.h>

/* ===================== 屏幕与几何（与 eye_blink_sim.py 完全一致） ===================== */
#define SCREEN_WIDTH        240U
#define SCREEN_HEIGHT       240U
#define EYE_CENTER_X        (SCREEN_WIDTH / 2)      /* 120 */
#define EYE_CENTER_Y        (SCREEN_HEIGHT / 2)     /* 120 */
#define EYE_W               220U
#define EYE_H               130U
#define EYE_HALF_H          (EYE_H / 2)             /* 65 */
#define IRIS_RADIUS         62U
#define PUPIL_RADIUS        42U
#define LID_EXTEND          10U                     /* 眼睑多边形超出眼角的长度 */
#define LID_STEPS           60U                     /* 曲线离散点数，与 Python steps=60 一致 */

/* Python: u_move_range = EYE_H/2 + 25 = 90 ; l_move_range = EYE_H/2 + 20 = 85 */
#define UPPER_MOVE_RANGE    ((EYE_H / 2) + 25U)     /* 90 */
#define LOWER_MOVE_RANGE    ((EYE_H / 2) + 20U)     /* 85 */
#define THRESHOLD_MAX       254U                    /* 睁合阈值范围 0~254 */

/* ===================== 状态定义（与 Python 一致） ===================== */
#define NOBLINK             0U
#define ENBLINK             1U   /* 合眼中 */
#define DEBLINK             2U   /* 睁眼中 */

#define BLINK_NATURAL       0U
#define BLINK_QUICK         1U
#define BLINK_SLOW          2U

/* ===================== 定点格式（避免浮点与三角运算，适配 Cortex-M0） ===================== */
/* focusLevel 采用 Q8：1.0 = 256；正弦表采用 Q12：1.0 = 4096 */
#define Q8_ONE              256
#define Q12_ONE             4096
#define SIN_LUT_LEN         128U

/* ===================== 时间常量（微秒，与 eye_blink_sim.py 一致） ===================== */
#define INITIAL_BLINK_INTERVAL  800000U     /* Python: next_blink_interval 初始值 */
#define CLOSE_DURATION_MIN      80000U
#define CLOSE_DURATION_MAX      150000U
#define OPEN_DURATION_MIN       120000U
#define OPEN_DURATION_MAX       250000U
#define BASE_INTERVAL_MIN       2000000U
#define BASE_INTERVAL_MAX       6000000U
#define SHORT_INTERVAL_MIN      300000U
#define SHORT_INTERVAL_MAX      1000000U
#define FOCUS_DURATION_MIN      10000000U
#define FOCUS_DURATION_MAX      30000000U
#define JITTER_INTERVAL_MIN     1000000U
#define JITTER_INTERVAL_MAX     3000000U

#define MAX_CONSECUTIVE         3U
#define CONSECUTIVE_PROB_Q8     77U         /* 0.3 * 256 */

/* ===================== LCD 颜色 RGB565（与 Python #RRGGBB 换算一致） ===================== */
#define COL_WHITE       0xFFFFU
#define COL_SCLERA      0xF7BFU   /* #f5f5ff */
#define COL_IRIS        0x7D3DU   /* #7b68ee */
#define COL_IRIS_OUT    0x49F1U   /* #483d8b */
#define COL_PUPIL       0x0841U   /* #080808 */
#define COL_SKIN        0x0000U   /* #000000 */

/* ===================== 眨眼状态机结构体 ===================== */
typedef struct {
    uint8_t  state;             /* NOBLINK / ENBLINK / DEBLINK */
    uint8_t  blinkType;         /* BLINK_NATURAL / BLINK_QUICK / BLINK_SLOW */
    uint8_t  consecutiveBlinks;
    uint8_t  maxConsecutive;
    uint8_t  focusLevelQ8;      /* 专注度 0.2~0.9 (Q8) */
    uint32_t startTime;
    uint32_t duration;
    uint32_t lastBlinkTime;
    uint32_t nextBlinkInterval;
    uint32_t focusChangeTime;
    uint32_t focusDuration;
    uint32_t closeDurationMin;
    uint32_t closeDurationMax;
    uint32_t openDurationMin;
    uint32_t openDurationMax;
} EyeBlink_t;

/* ===================== 随机数（Xorshift32，全整数，无需 libc rand） ===================== */
uint32_t fast_rand(void);
uint32_t random_range(uint32_t min, uint32_t max);

/* ===================== 眨眼状态机 ===================== */
void blink_init(EyeBlink_t *eye);
void blink_update(EyeBlink_t *eye, uint32_t currentTimeUs);
uint8_t blink_get_upper_threshold(EyeBlink_t *eye, uint32_t currentTimeUs);
uint8_t blink_get_lower_threshold(EyeBlink_t *eye, uint32_t currentTimeUs);
bool blink_is_blinking(EyeBlink_t *eye);

/* ===================== 几何与绘图 ===================== */
void eye_geom_init(void);
void drawEye(int eyeIndex, uint16_t iScale, int16_t eyeX, int16_t eyeY,
             uint8_t upperThreshold, uint8_t lowerThreshold, uint32_t current_us);
void updateEye(EyeBlink_t *eye, uint32_t currentTimeUs);
void frame(EyeBlink_t *eye, uint32_t currentTimeUs);
void loop(EyeBlink_t *eye, uint32_t *simulated_time_us, uint32_t step_us);

/* ===================== 宿主验证入口 ===================== */
int eye_blink_main(void);

/* ===================== LCD 底层接口（需根据实际硬件实现） ===================== */
extern void LCD_ClearScreen(uint16_t bg);
extern void LCD_FillEllipse(int16_t cx, int16_t cy, int16_t rw, int16_t rh, uint16_t color);
extern void LCD_DrawEllipseOutline(int16_t cx, int16_t cy, int16_t rw, int16_t rh, uint16_t color, uint8_t width);
extern void LCD_FillCircle(int16_t cx, int16_t cy, int16_t r, uint16_t color);
extern void LCD_FillPolygon(int16_t *pts, uint16_t point_cnt, uint16_t fill);

#endif /* EYE_BLINK_M0_H */
