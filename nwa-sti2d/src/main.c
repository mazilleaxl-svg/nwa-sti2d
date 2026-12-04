#include <stdint.h>
#include "screens.h"

const char eadk_app_name[] __attribute__((section(".rodata.eadk_app_name"))) = "Fiches";
const uint32_t eadk_api_level __attribute__((section(".rodata.eadk_api_level"))) = 0;

int main(void) {
  screen_home();
  return 0;
}
