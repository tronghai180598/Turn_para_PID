#include <stdio.h>
#include <math.h>

#include "kren_model.hpp"
#include "kren_ctrl.hpp"


int main(int argc, char* argv[]) {
    KrenMdl mdl = KrenMdl();
    KrenCtrl ctrl = KrenCtrl();
    
    float dt = 0.001;
    char sstr[32] = "asd.log";
    float uM = 0;
    float setFi;
    
    FILE * fw = fopen(sstr, "w+");
    int ticks = int(10.0 / dt);

    // Test with setpoint
    setFi = 500;
    for (int i = 0; i < ticks; ++i)
    {
        if(i > (ticks/2)) setFi = 0;
        uM = ctrl.updateCtrl(dt, setFi, mdl.getFi(), mdl.getVi());
        mdl.updateMdl(dt, uM);
        fprintf( fw, "%f %f %f %f\n", dt*i, mdl.getFi(), mdl.getVi(), uM);
    }
    fclose(fw);
// рисуем
   FILE *gp = popen("gnuplot -persist","w"); // gp - дескриптор канала
    if (gp == NULL)
    {
        printf("Error opening pipe to GNU plot.\n");
        return 0;
    }
    if(1){
      fprintf(gp, "\
  datafile = \"asd.log\"\n\
  set terminal png font arial 20 size 1600,800\n\
  set output \"aT1.png\"\n\
  set grid x y\n\
  plot \
  datafile using 1:2 title \"Fi\" w l lw 2 lc rgb \"#e08080\",\
  datafile using 1:3 title \"Vi\" w l lw 2 lc rgb \"#8080e0\",\
  datafile using 1:4 title \"Um\" w l lw 2 lc rgb \"#808080\"\n\
\
  set terminal svg size 630,300 font 'arial,12'\n\
  set output \"aT1.svg\"\n\
  set grid x y\n\
  plot \
  datafile using 1:2 title \"Fi\" w l lw 1 lc rgb \"#e08080\",\
  datafile using 1:3 title \"Vi\" w l lw 1 lc rgb \"#8080e0\",\
  datafile using 1:4 title \"Um\" w l lw 1 lc rgb \"#808080\"\n\
");

/*
  set terminal png font arial 20 size 1600,800\n\
  set output \"aT1.png\"\n\
  datafile using 1:4 title \"mVi\" w l lw 2 lc rgb \"#8080e0\",\
  datafile using 1:3 title \"mFi\" w l lw 2 lc rgb \"#e08080\",\
  datafile using 1:6 title \"uI\" w l lw 2 lc rgb \"#a0a0a0\",\
  datafile using 1:8 title \"kVi\" w l lw 2 lc rgb \"#000080\",\
  datafile using 1:7 title \"kFi\" w l lw 2 lc rgb \"#800000\",\
  datafile using 1:2 title \"Um\" w l lw 2 lc rgb \"#101010\"\n\

  datafile using 1:2 title \"Um\" w l lw 2 lc rgb \"#808080\",\
  datafile using 1:7 title \"kFi\" w l lw 2 lc rgb \"#800000\",\
  datafile using 1:8 title \"kVi\" w l lw 2 lc rgb \"#000080\"\n\



  set terminal svg size 630,262 font 'arial,12'\n\
  set output \"aT1.svg\"\n\
  datafile using 1:4 title \"mVi\" w l lw 1 lc rgb \"#8080e0\",\
  datafile using 1:3 title \"mFi\" w l lw 1 lc rgb \"#e08080\",\
  datafile using 1:6 title \"uI\" w l lw 1 lc rgb \"#a0a0a0\",\
  datafile using 1:8 title \"kVi\" w l lw 1 lc rgb \"#00080\",\
  datafile using 1:7 title \"kFi\" w l lw 1 lc rgb \"#800000\",\
  datafile using 1:2 title \"Um\" w l lw 1 lc rgb \"#101010\"\n\

  datafile using 1:2 title \"Um\" w l lw 1 lc rgb \"#808080\",\
  datafile using 1:7 title \"kFi\" w l lw 2 lc rgb \"#800000\",\
  datafile using 1:8 title \"kVi\" w l lw 1 lc rgb \"#000080\"\n\

*/
    }
    if(0){
      fprintf(gp, "\
  datafile = \"asd.log\"\n\
  set terminal png font arial 20 size 1024,600\n\
  set output \"aT1.png\"\n\
  set grid x y\n\
  plot \
  datafile using 1:3 title \"mFi\" w li lw 2 lc rgb \"#408080\",\
  datafile using 1:4 title \"mVi\" w li lw 2 lc rgb \"#804080\",\
  datafile using 1:7 title \"kFi\" w li lw 2 lc rgb \"#400000\",\
  datafile using 1:8 title \"kVi\" w li lw 2 lc rgb \"#400000\"\n\
");
    }
    pclose(gp);
  return 0;
}

