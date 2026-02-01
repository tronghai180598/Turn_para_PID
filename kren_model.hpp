#ifndef __KrenMdl_HPP
#define __KrenMdl_HPP

void integr(float dt, float inp, float tm, float& out);
void intert(float dt, float inp, float k, float tm, float& out);
void rldiff(float dt, float dinp, float tdf, float tm, float& out);
void saturate(float& val, float min, float max);


class KrenMdl {
protected:
  char msg[32];
public:
  float mTm;  /// время инерции двигателя и ESC проеобразователя частоты
  float mFi=0;  /// значение угла гиросокпа
  float mVi=0;  /// скорость изменения угла гиросокпа
  float mAc=0;  /// ускорение, которое пропорционально силе тяги

  KrenMdl(float Tm);
  KrenMdl();
  
  void setParam(float Tm);
  float getFi();
  float getVi();
  float updateMdl(float dt, float inp);
  char* print();
};

#endif /* __KrenMdl_HPP */