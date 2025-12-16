/*
 * motor.h
 *
 *  Created on: Dec 9, 2025
 *      Author: ASUS
 */

#ifndef INC_MOTOR_H_
#define INC_MOTOR_H_
#include "main.h"

class Motor{
private:
	TIM_HandleTypeDef* htim;
	uint32_t ileriKanal;
	uint32_t geriKanal;
	uint32_t pwm_degeri;
public:
	Motor(TIM_HandleTypeDef* _htim, uint32_t _ileriKanal, uint32_t _geriKanal);

	void Hiz(uint8_t hiz);

	void hizPot(uint32_t adcDegeri);

	void Baslat();
};



#endif /* INC_MOTOR_H_ */
