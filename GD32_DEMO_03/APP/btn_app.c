#include "btn_app.h"
#include "ebtn.h" 

/* 1. 定义按键参数实例 */
// 参数宏: EBTN_PARAMS_INIT(
//     按下消抖时间ms, 释放消抖时间ms,
//     单击有效最短按下时间ms, 单击有效最长按下时间ms,
//     多次单击最大间隔时间ms,
//     长按(KeepAlive)事件周期ms (0禁用),
//     最大连续有效点击次数 (e.g., 1=单击, 2=双击, ...)
// )
const ebtn_btn_param_t defaul_ebtn_param = EBTN_PARAMS_INIT(
    20,     // time_debounce: 按下稳定 20ms
    20,     // time_debounce_release: 释放稳定 20ms
    50,     // time_click_pressed_min: 最短单击按下 50ms
    500,    // time_click_pressed_max: 最长单击按下 500ms (超过则不算单击)
    300,    // time_click_multi_max: 多次单击最大间隔 300ms (两次点击间隔超过则重新计数)
    500,    // time_keepalive_period: 长按事件周期 500ms (按下超过 500ms 后，每 500ms 触发一次)
    5       // max_consecutive: 最多支持 5 连击
);

typedef enum
{
    USER_BUTTON_0 = 0,
    USER_BUTTON_1,
    USER_BUTTON_2,
    USER_BUTTON_3,
    USER_BUTTON_4,
    USER_BUTTON_5,
    USER_BUTTON_MAX,
} user_button_t;

static ebtn_btn_t btns[] = 
{
	EBTN_BUTTON_INIT(USER_BUTTON_0, &defaul_ebtn_param),
	EBTN_BUTTON_INIT(USER_BUTTON_1, &defaul_ebtn_param),
	EBTN_BUTTON_INIT(USER_BUTTON_2, &defaul_ebtn_param),
	EBTN_BUTTON_INIT(USER_BUTTON_3, &defaul_ebtn_param),
	EBTN_BUTTON_INIT(USER_BUTTON_4, &defaul_ebtn_param),
	EBTN_BUTTON_INIT(USER_BUTTON_5, &defaul_ebtn_param),
};

uint8_t prv_btn_get_state(struct ebtn_btn *btn)
{
	switch (btn->key_id)
	{
	case USER_BUTTON_0:
		return !HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_3);
	case USER_BUTTON_1:
		return !HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_2);
	case USER_BUTTON_2:
		return !HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_5);
	case USER_BUTTON_3:
		return !HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_4);
	case USER_BUTTON_4:
		return !HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13);
	case USER_BUTTON_5:
		return !HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_6);
	default:
		// 对于组合键或其他未明确处理的 ID，返回 0
		return 0;
	}	
}

// EBTN_EVT_ONPRESS = 0x00, /*!< 按下事件 - 检测到有效按下时发送 */
// EBTN_EVT_ONRELEASE,      /*!< 释放事件 - 检测到有效释放事件时发送 (从活动到非活动) */
// EBTN_EVT_ONCLICK,        /*!< 单击事件 - 发生有效的按下和释放事件序列时发送 */
// EBTN_EVT_KEEPALIVE,      /*!< 保持活动事件 - 按钮处于活动状态时定期发送 */

void prv_btn_event(struct ebtn_btn *btn, ebtn_evt_t evt)
{
	// 只处理单击/双击事件
	if (evt == EBTN_EVT_ONCLICK)
	{
		uint16_t click_cnt = ebtn_click_get_count(btn);

		switch (btn->key_id)
		{
		// --- 普通按键逻辑 ---
		case USER_BUTTON_0:
			if (click_cnt == 1)
			{
				ucLed[0] = 1;
			} // 单击点亮
			else if (click_cnt == 2)
			{
				ucLed[0] = 0;
			} // 双击熄灭
			break;
		case USER_BUTTON_1:
			if (click_cnt == 1)
			{
				ucLed[1] = 1;
			}
			else if (click_cnt == 2)
			{
				ucLed[1] = 0;
			}
			break;
		case USER_BUTTON_2:
			if (click_cnt == 1)
			{
				ucLed[2] = 1;
			}
			else if (click_cnt == 2)
			{
				ucLed[2] = 0;
			}
			break;
		case USER_BUTTON_3:
			if (click_cnt == 1)
			{
				ucLed[3] = 1;
			}
			else if (click_cnt == 2)
			{
				ucLed[3] = 0;
			}
			break;
		case USER_BUTTON_4:
			if (click_cnt == 1)
			{
				ucLed[4] = 1;
			}
			else if (click_cnt == 2)
			{
				ucLed[4] = 0;
			}
			break;
		case USER_BUTTON_5:
			if (click_cnt == 1)
			{
				ucLed[5] = 1;
			}
			else if (click_cnt == 2)
			{
				ucLed[5] = 0;
			}
			break;
		default:
			// 其他按键或未处理的点击次数
			break;
		}
	}
}

void app_ebtn_init(void)
{
	ebtn_init(btns, EBTN_ARRAY_SIZE(btns), NULL, 0, prv_btn_get_state, prv_btn_event);
}

void btn_task(void)
{
	ebtn_process(HAL_GetTick());
}


//按键0+按键1 复制ucled
//按键0+按键2 粘贴ucled
//按键0+按键3 剪切ucled（复制完后全部熄灭）



