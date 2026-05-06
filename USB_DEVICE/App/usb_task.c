#include "usb_task.h"
#include "BMI088Middleware.h"
#include "BMI088driver.h"
#include "BMI088reg.h"

extern float yaw,roll,pitch;

void usb_task(void const * argument)
{
	uint8_t tx_buf[16]={0};
	uint32_t temp=0;
	tx_buf[12]=0x00;
	tx_buf[13]=0x00;
	tx_buf[14]=0x80;
	tx_buf[15]=0x7f;
	while(1){
		
		*(float *)&tx_buf[0]=roll;
		*(float *)&tx_buf[4]=pitch;
		*(float *)&tx_buf[8]=yaw;
		usb_data_send(tx_buf,16);
		osDelay(10);
	}
}

