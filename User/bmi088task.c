#include "bmi088task.h"
#include "math.h"
#define PI 3.1415926f

extern bmi088_real_data_t mydata;

float yaw=0,roll=0,pitch=0;

void BMI088Read(void const * argument){
	uint8_t error;
	error=BMI088_init();
	while(error!=BMI088_NO_ERROR){
		error=BMI088_init();
	}
	while(1){
		BMI088_read(&mydata.gyro[0],&mydata.accel[0],&mydata.temp);
		yaw+=mydata.gyro[2]*0.01*57.2958f;
		roll+=mydata.gyro[0]*0.01;
		pitch+=mydata.gyro[1]*0.01;
		float acc_roll=atan2f(mydata.accel[1],mydata.accel[2])*57.2958f;
		float acc_pitch=atan2f(-mydata.accel[0],sqrtf(mydata.accel[1]*mydata.accel[1]+mydata.accel[2]*mydata.accel[2]))*57.2958f;
		roll=roll*0.99f+acc_roll*0.01f;
		pitch=pitch*0.99f+acc_pitch*0.01f;
		vTaskDelay(10);
	}
}

void dipanjiesuan(float vx,float vy,float omega){//地盘解算任务
	float v[4]={0};//1-左上，2右上，3右下，4左下
	float r=0;
	float theta[2]={0};
	v[0]=-vx*cosf(PI/4)-vy*sinf(PI/4)+omega*r;
	v[1]=vx*cosf(PI/4)-vy*sinf(PI/4)+omega*r;
	v[2]=sqrtf((vx+omega*r*cosf(PI/4))*(vx+omega*r*cosf(PI/4))+(vy+omega*r*cosf(PI/4))*(vy+omega*r*cosf(PI/4)));
	v[3]=sqrtf((vx-omega*r*cosf(PI/4))*(vx-omega*r*cosf(PI/4))+(vy+omega*r*cosf(PI/4))*(vy+omega*r*cosf(PI/4)));
	theta[0]=atan2f((vx+omega*r*cosf(PI/4)),(vy+omega*r*cosf(PI/4)));
	theta[1]=atan2f((vx-omega*r*cosf(PI/4)),(vy+omega*r*cosf(PI/4)));
}