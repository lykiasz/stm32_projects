/*
 * lab.cpp
 *
 * Created on: Nov 18, 2025
 * Author: ASUS
 */
#include "motor.h"
#include <cmath>
#include <algorithm>
#include "stm32f4xx_hal.h"

// Constructor
Motor::Motor(TIM_HandleTypeDef* _htim, uint32_t _ileriKanal, uint32_t _geriKanal) {
    this->htim = _htim;
    this->ileriKanal = _ileriKanal;
    this->geriKanal = _geriKanal;
    this->pwm_degeri = 0;
}

// Başlatma Fonksiyonu
void Motor::Baslat() {
    HAL_TIM_PWM_Start(this->htim, this->ileriKanal);
    HAL_TIM_PWM_Start(this->htim, this->geriKanal);
}

// Temel Hız Fonksiyonu (-100 ile +100 arası)
void Motor::Hiz(uint8_t hiz){
    // 1. Sınırlandırma
    if(hiz > 100) hiz = 100;
    if(hiz < -100) hiz = -100;

    // 2. PWM Hesaplama
    pwm_degeri = (uint32_t)(std::abs(hiz) * 10); // ARR 1000 ise *10

    // 3. Yön Kontrolü
    if(hiz > 0){
        // İLERİ
        __HAL_TIM_SET_COMPARE(this->htim, this->ileriKanal, pwm_degeri);
        __HAL_TIM_SET_COMPARE(this->htim, this->geriKanal, 0);
    }
    else if(hiz < 0){
        // GERİ
        __HAL_TIM_SET_COMPARE(this->htim, this->geriKanal, pwm_degeri);
        __HAL_TIM_SET_COMPARE(this->htim, this->ileriKanal, 0);
    }
    else {
        __HAL_TIM_SET_COMPARE(this->htim, this->ileriKanal, 0);
        __HAL_TIM_SET_COMPARE(this->htim, this->geriKanal, 0);
    }
}

// ADC'den gelen 0-4095 değerini alır, motoru sürer.
void Motor::hizPot(uint32_t adcDegeri) {
    // ADC (0-4095) -> Hız (-100 ile +100) dönüşümü
    // Orta nokta (2048) -> 0 Hız
    int hesaplananHiz = ((int)adcDegeri - 2048) / 20;

    if (hesaplananHiz > -5 && hesaplananHiz < 5) {
        hesaplananHiz = 0;
    }

    // Yukarıdaki Hiz fonksiyonunu çağır
    this->Hiz(hesaplananHiz);
}
