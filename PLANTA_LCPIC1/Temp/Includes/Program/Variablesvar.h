/* Automation Studio generated header file */
/* Do not edit ! */

#ifndef _BUR_1797366391_4_
#define _BUR_1797366391_4_

#include <bur/plctypes.h>

/* Constants */
#ifdef _REPLACE_CONST
#else
#endif


/* Variables */
_BUR_LOCAL plcbit LigaTemp;
_BUR_LOCAL plcbit LigaNivel;
_BUR_LOCAL plcbit ModoSimulacao;
_BUR_LOCAL float Nivel_Simulado_R;
_BUR_LOCAL float Ts;
_BUR_LOCAL float Temp_Simulada_R;
_BUR_LOCAL float Saida_Nivel;
_BUR_LOCAL float Saida_Temp;
_BUR_LOCAL signed short ChaveEstaticaPWM_I;
_BUR_LOCAL signed short SetpointTemp_I;
_BUR_LOCAL float SetpointTemp_R;
_BUR_LOCAL float ComandoInversor_R;
_BUR_LOCAL signed short SetpointNivel_I;
_BUR_LOCAL float SetpointNivel_R;
_BUR_LOCAL struct MTBasicsPID Controle_Temp;
_BUR_LOCAL struct MTBasicsPID Controle_Nivel;
_BUR_LOCAL signed short SensorNivel_I;
_BUR_LOCAL signed short ComandoInversor_I;
_BUR_LOCAL float SensorNivel_R;
_BUR_LOCAL plcbit HabilitaInversor;
_BUR_LOCAL float ChaveEstaticaPWM_R;
_BUR_LOCAL float TemperaturaDaAgua_R;
_BUR_LOCAL signed short TemperaturaDaAgua_I;
_BUR_LOCAL plcbit BotaoEmergencia;
_BUR_LOCAL plcbit ContatorGeral;
_BUR_LOCAL struct r_trig R_TRIG_01;





__asm__(".section \".plc\"");

/* Used IEC files */
__asm__(".ascii \"iecfile \\\"Logical/Program/Variables.var\\\" scope \\\"local\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/MTBasics/MTBasics.fun\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/runtime/runtime.fun\\\" scope \\\"global\\\"\\n\"");

/* Exported library functions and function blocks */

__asm__(".previous");


#endif /* _BUR_1797366391_4_ */

