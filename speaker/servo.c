#include "servo.h"
#include "cybsp.h"
#include "cy_utils.h"

// The servo only goes between 0 and 180 degrees. Don't pass in anything else!
void set_servo_degrees (XMC_CCU4_MODULE_t * module , XMC_CCU4_SLICE_t *ccu4_slice, const uint32_t shadow_transfer_mask, float degrees) {
    if (degrees < -1 || degrees > 181) return;
    int compare_value =  141U + (degrees / 180.0 * 562U);
    XMC_CCU4_SLICE_SetTimerCompareMatch(ccu4_slice, compare_value);
    XMC_CCU4_EnableShadowTransfer(module, shadow_transfer_mask);
};

Displaying main.c.