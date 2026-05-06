#ifndef __BMI088TASK_H_
#define __BMI088TASK_H_

#include "main.h"
#include "cmsis_os.h"
#include "dma.h"
#include "spi.h"
#include "tim.h"
#include "usb_device.h"
#include "gpio.h"
#include "BMI088Middleware.h"
#include "BMI088driver.h"
#include "BMI088reg.h"

void BMI088Read(void const * argument);
	

#endif