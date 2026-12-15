#define _DEFAULT_INCLUDE
#include <bur\plctypes.h>
#include "C:/projects/Palmeira/Palmeira/PLANTA_LCPIC/Palmeira/Temp/Objects/Config1/X20CP0483/Program/Mainst.h"
#line 1 "C:/projects/Palmeira/Palmeira/PLANTA_LCPIC/Palmeira/Logical/Program/Main.nodebug"
#line 1 "C:/projects/Palmeira/Palmeira/PLANTA_LCPIC/Palmeira/Logical/Program/Main.st"
void __BUR__ENTRY_INIT_FUNCT__(void){{

(Controle_Nivel.PIDParameters.Gain=(2.00000000000000000000E+00));

(Controle_Nivel.PIDParameters.IntegrationTime=(5.00000000000000000000E+01));
(Controle_Nivel.PIDParameters.DerivativeTime=0);
(Controle_Nivel.PIDParameters.FilterTime=0);
(Controle_Nivel.MinOut=0);
(Controle_Nivel.MaxOut=10);
(Controle_Nivel.Enable=1);


(ComandoInversor_I=0);
(ComandoInversor_R=0);
(LigaNivel=0);


(Controle_Temp.PIDParameters.Gain=600);
(Controle_Temp.PIDParameters.IntegrationTime=(600/(1.41800001263618469238E-01)));
(Controle_Temp.PIDParameters.DerivativeTime=0);
(Controle_Temp.PIDParameters.FilterTime=0);
(Controle_Temp.MinOut=0);
(Controle_Temp.MaxOut=20);
(Controle_Temp.Enable=1);


(ChaveEstaticaPWM_R=0);
(ChaveEstaticaPWM_I=0);
(LigaTemp=0);


(ModoSimulacao=0);
(Ts=(1.00000001490116119385E-01));
(Nivel_Simulado_R=(0.00000000000000000000E+00));
(Temp_Simulada_R=(2.50000000000000000000E+01));
(ContatorGeral=1);
}}
#line 37 "C:/projects/Palmeira/Palmeira/PLANTA_LCPIC/Palmeira/Logical/Program/Main.nodebug"
#line 39 "C:/projects/Palmeira/Palmeira/PLANTA_LCPIC/Palmeira/Logical/Program/Main.st"
void _CYCLIC __BUR__ENTRY_CYCLIC_FUNCT__(void){{


if(ModoSimulacao){
(SensorNivel_R=Nivel_Simulado_R);
(TemperaturaDaAgua_R=Temp_Simulada_R);

}else{

(SensorNivel_R=((((8.93000030517578125000E+00)*(9.99999974737875163555E-05))*(float)SensorNivel_I)+(1.82999998331069946289E-01)));

(TemperaturaDaAgua_R=((((5.03000020980834960938E+00)*(1.00000004749745130539E-03))*(float)TemperaturaDaAgua_I)-(1.51999998092651367188E+01)));
}


if(BotaoEmergencia){
(LigaNivel=0);
(LigaTemp=0);
(HabilitaInversor=0);
(ChaveEstaticaPWM_R=0);
}else{
if(ContatorGeral){

if((LigaNivel&((SensorNivel_R<25)))){
(HabilitaInversor=1);
(Controle_Nivel.SetValue=SetpointNivel_R);
(Controle_Nivel.ActValue=SensorNivel_R);
MTBasicsPID(&Controle_Nivel);
if(ModoSimulacao){
(ComandoInversor_R=Controle_Nivel.Out);
}else{
(ComandoInversor_R=(Controle_Nivel.Out+11000));
}
}else{
(HabilitaInversor=0);
(ComandoInversor_R=0);
}


if((LigaTemp&((SensorNivel_R>=12))&((TemperaturaDaAgua_R<45))&(HabilitaInversor^1))){
(Controle_Temp.SetValue=SetpointTemp_R);
(Controle_Temp.ActValue=TemperaturaDaAgua_R);
MTBasicsPID(&Controle_Temp);
(ChaveEstaticaPWM_R=Controle_Temp.Out);
}else{
(ChaveEstaticaPWM_R=0);
}
}else{
(HabilitaInversor=0);
(ComandoInversor_R=(0.00000000000000000000E+00));
(ChaveEstaticaPWM_R=(0.00000000000000000000E+00));
}
}


if(ModoSimulacao){


(Nivel_Simulado_R=(Nivel_Simulado_R+(((1.68800000101327896118E-02)*Ts)*ComandoInversor_R)));


if(((Nivel_Simulado_R>(3.00000000000000000000E+01)))){
(Nivel_Simulado_R=(3.00000000000000000000E+01));
}else if(((Nivel_Simulado_R<(0.00000000000000000000E+00)))){
(Nivel_Simulado_R=(0.00000000000000000000E+00));
}



(Temp_Simulada_R=((((6.17300000000000000000E+03)*Temp_Simulada_R)+(((2.50000000000000000000E+01)+((1.95599994659423828125E+01)*ChaveEstaticaPWM_R))*Ts))/((6.17300000000000000000E+03)+Ts)));
}


(SetpointNivel_I=(signed short)(((1.09222998046875000000E+03)*SetpointNivel_R)>=0.0?((1.09222998046875000000E+03)*SetpointNivel_R)+0.5:((1.09222998046875000000E+03)*SetpointNivel_R)-0.5));
(ComandoInversor_I=(signed short)(((3.27669995117187500000E+03)*ComandoInversor_R)>=0.0?((3.27669995117187500000E+03)*ComandoInversor_R)+0.5:((3.27669995117187500000E+03)*ComandoInversor_R)-0.5));
(SetpointTemp_I=(signed short)(((7.28150024414062500000E+02)*SetpointTemp_R)>=0.0?((7.28150024414062500000E+02)*SetpointTemp_R)+0.5:((7.28150024414062500000E+02)*SetpointTemp_R)-0.5));
(ChaveEstaticaPWM_I=(signed short)(((1.63834997558593750000E+03)*ChaveEstaticaPWM_R)>=0.0?((1.63834997558593750000E+03)*ChaveEstaticaPWM_R)+0.5:((1.63834997558593750000E+03)*ChaveEstaticaPWM_R)-0.5));

}}
#line 117 "C:/projects/Palmeira/Palmeira/PLANTA_LCPIC/Palmeira/Logical/Program/Main.nodebug"
#line 119 "C:/projects/Palmeira/Palmeira/PLANTA_LCPIC/Palmeira/Logical/Program/Main.st"
void _EXIT __BUR__ENTRY_EXIT_FUNCT__(void){{
}}
#line 120 "C:/projects/Palmeira/Palmeira/PLANTA_LCPIC/Palmeira/Logical/Program/Main.nodebug"

void __AS__ImplInitMain_st(void){__BUR__ENTRY_INIT_FUNCT__();}

__asm__(".section \".plc\"");
__asm__(".ascii \"iecfile \\\"Logical/Global.typ\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/operator/operator.typ\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/runtime/runtime.typ\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/astime/astime.typ\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/AsIecCon/AsIecCon.typ\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/MTBasics/MTBasics.typ\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/brsystem/brsystem.typ\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/sys_lib/sys_lib.typ\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/MTTypes/MTTypes.typ\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/operator/operator.fun\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/runtime/runtime.fun\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/astime/astime.fun\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/AsIecCon/AsIecCon.fun\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/MTBasics/MTBasics.fun\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/brsystem/brsystem.fun\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/sys_lib/sys_lib.fun\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/MTTypes/MTTypes.fun\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Global.var\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/operator/operator.var\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/runtime/runtime.var\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/astime/astime.var\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/AsIecCon/AsIecCon.var\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/MTBasics/MTBasics.var\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/brsystem/brsystem.var\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/sys_lib/sys_lib.var\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/MTTypes/MTTypes.var\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Program/Types.typ\\\" scope \\\"local\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Program/Variables.var\\\" scope \\\"local\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"C:/projects/Palmeira/Palmeira/PLANTA_LCPIC/Palmeira/Temp/Objects/Config1/X20CP0483/Program/Main.st.var\\\" scope \\\"local\\\"\\n\"");
__asm__(".ascii \"plcreplace \\\"C:/projects/Palmeira/Palmeira/PLANTA_LCPIC/Palmeira/Temp/Objects/Config1/X20CP0483/Program/Main.st.c\\\" \\\"C:/projects/Palmeira/Palmeira/PLANTA_LCPIC/Palmeira/Logical/Program/Main.st\\\"\\n\"");
__asm__(".previous");
