#ifndef __KrenCtrl_HPP
#define __KrenCtrl_HPP

class KrenCtrl {
public:
  float Um=0;
  float Kpf,
        Kp,  /// пропорциональный коэффициент
        Ki,  /// интегральный коэффициент
        Kd;  /// дифференциальный коэффициент

  void setCtrlParam();
  void setKpf(float val) { Kpf = val; resetIntegral(); }
  void setKp(float val) { Kp = val; resetIntegral(); }
  void setKi(float val) { Ki = val; resetIntegral(); }
  void setKd(float val) { Kd = val; }
  void resetIntegral() { e_int = 0; e_old = 0; }
  KrenCtrl();
  float updateCtrl(float dt, float setFi, float Fi, float Vi);
  
private:
  float e_old = 0;
  float e_int = 0;
};

#endif /* __KrenCtrl_HPP */