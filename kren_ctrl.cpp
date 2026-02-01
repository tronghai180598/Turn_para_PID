#include "kren_ctrl.hpp"
#include "kren_model.hpp"
#include <math.h>

KrenCtrl::KrenCtrl(){
  e_old = 0;
  e_int = 0;
  setCtrlParam();
}

void KrenCtrl::setCtrlParam(){
  Kpf = 2.0;
  Kp = 2.0;
  Ki = 0.5;
  Kd = 0.02;
}

float KrenCtrl::updateCtrl(float dt, float setFi, float Fi, float Vi){
  float erFi = setFi - Fi;
  float setVi = erFi * Kpf - Vi;
  float e = setVi - Vi;
  // P term
  float p = Kp * e;
  // I term
  e_int += e * dt;
  float i = Ki * e_int;
  // D term
  float d = Kd * (e - e_old) / dt;
  e_old = e;
  // PID output
  Um = p + i + d;
  saturate(Um, -1000, 1000);
  
  return Um;
}
