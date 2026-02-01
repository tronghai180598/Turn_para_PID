#include "kren_model.hpp"
#include <math.h>
#include <stdio.h>

void integr(float dt, float inp, float tm, float& out){  if(tm > dt) out += inp * dt / tm; };

void intert(float dt, float inp, float k, float tm, float& out){  
  if(tm > dt) out += (inp * k - out) * dt / tm; 
  else out = inp * k; 
};
void rldiff(float dt, float dinp, float tdf, float tm, float& out){ if(tm > dt) out += dinp * tdf/tm - out * dt / tm; };

void saturate(float& val, float min, float max){  val = (val < min)?min:(val>max?max:val); }

KrenMdl::KrenMdl(float Tm) { mTm = Tm; mFi = 0; mVi = 0; mAc = 0; };
KrenMdl::KrenMdl() { mTm = 0.15; mFi = 0; mVi = 0; mAc = 0;};

void KrenMdl::setParam(float Tm) { mTm = Tm;}

/* 
    ________      ______     ______
_u_|___1____|_dv_|__1___|_V_|__1___|_Fi_
   |(1+sTm)|     |  s   |   |  s   |
   |________|    |______|   |______|
*/
float KrenMdl::updateMdl(float dt, float inp) {
  intert(dt, inp, 6.5, mTm, mAc);
  integr(dt, mAc, 1, mVi);
  integr(dt, mVi, 1, mFi);
  return mFi;
};

char* KrenMdl::print() {
  sprintf(msg, " %f %f", getFi(), getVi());
  return msg;
};

float KrenMdl::getFi() {return mFi;}
float KrenMdl::getVi() {return mVi;}

