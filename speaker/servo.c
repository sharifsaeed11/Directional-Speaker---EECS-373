#include "servo.h"
#include "cybsp.h"
#include "cy_utils.h"

extern volatile float curr_degrees_x;
extern volatile float curr_degrees_y;

// The servo only goes between 0 and 180 degrees. Don't pass in anything else!
void set_servo_degrees (XMC_CCU4_MODULE_t * module , XMC_CCU4_SLICE_t *ccu4_slice, const uint32_t shadow_transfer_mask, float degrees) {
    if (degrees < -1 || degrees > 181) return;
    int compare_value =  141U + (degrees / 180.0 * 562U);
    XMC_CCU4_SLICE_SetTimerCompareMatch(ccu4_slice, compare_value);
    XMC_CCU4_EnableShadowTransfer(module, shadow_transfer_mask);
};

void check_joystick () {
    XMC_VADC_GROUP_ScanTriggerConversion(VADC_G0);
    XMC_VADC_GROUP_ScanTriggerConversion(VADC_G2);

    int x_val = XMC_VADC_GROUP_GetResult(VADC_G0, 0);
    int y_val = XMC_VADC_GROUP_GetResult(VADC_G2, 0);
    int home  = XMC_GPIO_GetInput(XMC_GPIO_PORT1, 9);

        if (!home) {
            curr_degrees_x = 90;
            curr_degrees_y = 90;
            set_servo_degrees(CCU40, CCU40_CC42, XMC_CCU4_SHADOW_TRANSFER_SLICE_2, curr_degrees_x);
            set_servo_degrees(CCU40, CCU40_CC43, XMC_CCU4_SHADOW_TRANSFER_SLICE_3, curr_degrees_y);
        } else {
            if      (x_val > 2750) curr_degrees_x -= 0.25f;
            else if (x_val < 2600) curr_degrees_x += 0.25f;
   
            if      (y_val > 2750) curr_degrees_y -= 0.25f;
            else if (y_val < 2600) curr_degrees_y += 0.25f;
   
            if (curr_degrees_x < MIN_DEG) curr_degrees_x = MIN_DEG;
            if (curr_degrees_x > MAX_DEG) curr_degrees_x = MAX_DEG;
            if (curr_degrees_y < MIN_DEG) curr_degrees_y = 90.0;
            if (curr_degrees_y > MAX_DEG) curr_degrees_y = MAX_DEG;
   
            set_servo_degrees(CCU40, CCU40_CC42, XMC_CCU4_SHADOW_TRANSFER_SLICE_2, curr_degrees_x);
            set_servo_degrees(CCU40, CCU40_CC43, XMC_CCU4_SHADOW_TRANSFER_SLICE_3, curr_degrees_y);
        }
}

// int main(void)
// {
//     cy_rslt_t result;
//     float curr_degrees_x = 90;
//     float curr_degrees_y = 90;

//     /* Initialize the device and board peripherals */
//     result = cybsp_init();
//     if (result != CY_RSLT_SUCCESS)
//     {
//         CY_ASSERT(0);
//     }

//     float MIN_DEG = 10.0;
//     float MAX_DEG = 170.0;

//     while (1) {
//         XMC_VADC_GROUP_ScanTriggerConversion(VADC_G0);
//         XMC_VADC_GROUP_ScanTriggerConversion(VADC_G1);
//         XMC_Delay(5);

//         int x_val = XMC_VADC_GROUP_GetResult(VADC_G0, 0);
//         int y_val = XMC_VADC_GROUP_GetResult(VADC_G1, 0);
//         int home  = XMC_GPIO_GetInput(XMC_GPIO_PORT1, 0);
//         // printf("X: %d  |  Y: %d\n", x_val, y_val);

//         if (!home) {
//             curr_degrees_x = 90;
//             curr_degrees_y = 90;
//             set_servo_degrees(CCU40, CCU40_CC40, XMC_CCU4_SHADOW_TRANSFER_SLICE_0, curr_degrees_x);
//             set_servo_degrees(CCU40, CCU40_CC41, XMC_CCU4_SHADOW_TRANSFER_SLICE_1, curr_degrees_y);
//         } else {
//             if      (x_val > 2750) curr_degrees_x -= 0.25f;
//             else if (x_val < 2600) curr_degrees_x += 0.25f;

//             if      (y_val > 2750) curr_degrees_y -= 0.25f;
//             else if (y_val < 2600) curr_degrees_y += 0.25f;

//             if (curr_degrees_x < MIN_DEG) curr_degrees_x = MIN_DEG;
//             if (curr_degrees_x > MAX_DEG) curr_degrees_x = MAX_DEG;
//             if (curr_degrees_y < MIN_DEG) curr_degrees_y = 90.0;
//             if (curr_degrees_y > MAX_DEG) curr_degrees_y = MAX_DEG;

//             set_servo_degrees(CCU40, CCU40_CC40, XMC_CCU4_SHADOW_TRANSFER_SLICE_0, curr_degrees_x);
//             set_servo_degrees(CCU40, CCU40_CC41, XMC_CCU4_SHADOW_TRANSFER_SLICE_1, curr_degrees_y);
//         }
//     }

// }