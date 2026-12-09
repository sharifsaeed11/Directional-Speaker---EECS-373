#include "cybsp.h"
#include "cy_utils.h"

#define MIN_DEG 10.0
#define MAX_DEG 170.0

// The servo only goes between 0 and 180 degrees. Don't pass in anything else!
void set_servo_degrees (XMC_CCU4_MODULE_t * module , XMC_CCU4_SLICE_t *ccu4_slice, const uint32_t shadow_transfer_mask, float degrees);
void check_joystick ();
int example_main();