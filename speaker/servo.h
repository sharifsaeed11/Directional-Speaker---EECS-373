#include "cybsp.h"
#include "cy_utils.h"
#include "xmc_ccu4.h"

// The servo only goes between 0 and 180 degrees. Don't pass in anything else!
void set_servo_degrees (XMC_CCU4_MODULE_t * module , XMC_CCU4_SLICE_t *ccu4_slice, const uint32_t shadow_transfer_mask, float degrees);

// main.c from branch servo as an example function.
void servo_ex();