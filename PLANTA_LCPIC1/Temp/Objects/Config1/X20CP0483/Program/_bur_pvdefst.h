#ifndef __AS__TYPE_MTPIDParametersType
#define __AS__TYPE_MTPIDParametersType
typedef struct MTPIDParametersType
{	float Gain;
	float IntegrationTime;
	float DerivativeTime;
	float FilterTime;
} MTPIDParametersType;
#endif

#ifndef __AS__TYPE_MTPIDIntegrationEnum
#define __AS__TYPE_MTPIDIntegrationEnum
typedef enum MTPIDIntegrationEnum
{	mtINTEGRATION_FREE = 0,
	mtHOLD_INTEGRATION_POSITIVE = 1,
	mtHOLD_INTEGRATION_NEGATIVE = -1,
} MTPIDIntegrationEnum;
#endif

#ifndef __AS__TYPE_MTCommType
#define __AS__TYPE_MTCommType
typedef struct MTCommType
{	signed long ID;
	plcbit Valid;
	unsigned long Counter;
} MTCommType;
#endif

#ifndef __AS__TYPE_MTTransferFcnType
#define __AS__TYPE_MTTransferFcnType
typedef struct MTTransferFcnType
{	MTCommType Communication;
	float Numerator[6];
	float Denominator[6];
	float SampleTime;
	signed long CheckID;
} MTTransferFcnType;
#endif

#ifndef __AS__TYPE_MTBasicsPIDInternalType
#define __AS__TYPE_MTBasicsPIDInternalType
typedef struct MTBasicsPIDInternalType
{	float CycleTime;
	plcbit ParametersValid;
	MTPIDParametersType PIDParameters;
	float MinOut;
	float MaxOut;
	plcbit Invert;
	float ControlError;
	float ControlErrorOld;
	float Out;
	MTPIDIntegrationEnum HoldIntegration;
	float IntegrationPartPresetValue;
	plcbit SetIntegrationPart;
	plcbit SetIntegrationPartOld;
	plcbit EnableTrackingOld;
	signed long PID_StatusID;
	plcbit UpdateOld;
	plcbit EnableOld;
	plcbit EnableDone;
	plcbit DisabledBusy;
	unsigned long CounterOld;
	plcbit SysRefParaNew;
	MTTransferFcnType SystemReference;
} MTBasicsPIDInternalType;
#endif

struct r_trig
{	plcbit CLK;
	plcbit Q;
	plcbit M;
};
_BUR_PUBLIC void r_trig(struct r_trig* inst);
struct MTBasicsPID
{	MTPIDParametersType PIDParameters;
	float MinOut;
	float MaxOut;
	float SetValue;
	float ActValue;
	float IntegrationPartPresetValue;
	float TrackingValue;
	MTPIDIntegrationEnum HoldIntegration;
	signed long StatusID;
	float Out;
	float ControlError;
	float ProportionalPart;
	float IntegrationPart;
	float DerivativePart;
	MTPIDIntegrationEnum IntegrationStatus;
	unsigned long SystemReference;
	MTBasicsPIDInternalType Internal;
	plcbit Enable;
	plcbit Invert;
	plcbit Update;
	plcbit SetIntegrationPart;
	plcbit HoldOut;
	plcbit EnableTracking;
	plcbit Busy;
	plcbit Active;
	plcbit Error;
	plcbit UpdateDone;
	plcbit TrackingActive;
};
_BUR_PUBLIC void MTBasicsPID(struct MTBasicsPID* inst);
_BUR_LOCAL struct r_trig R_TRIG_01;
_BUR_LOCAL plcbit ContatorGeral;
_BUR_LOCAL plcbit BotaoEmergencia;
_BUR_LOCAL signed short TemperaturaDaAgua_I;
_BUR_LOCAL float TemperaturaDaAgua_R;
_BUR_LOCAL float ChaveEstaticaPWM_R;
_BUR_LOCAL plcbit HabilitaInversor;
_BUR_LOCAL float SensorNivel_R;
_BUR_LOCAL signed short ComandoInversor_I;
_BUR_LOCAL signed short SensorNivel_I;
_BUR_LOCAL struct MTBasicsPID Controle_Nivel;
_BUR_LOCAL struct MTBasicsPID Controle_Temp;
_BUR_LOCAL float SetpointNivel_R;
_BUR_LOCAL signed short SetpointNivel_I;
_BUR_LOCAL float ComandoInversor_R;
_BUR_LOCAL float SetpointTemp_R;
_BUR_LOCAL signed short SetpointTemp_I;
_BUR_LOCAL signed short ChaveEstaticaPWM_I;
_BUR_LOCAL float Saida_Temp;
_BUR_LOCAL float Saida_Nivel;
_BUR_LOCAL float Temp_Simulada_R;
_BUR_LOCAL float Ts;
_BUR_LOCAL float Nivel_Simulado_R;
_BUR_LOCAL plcbit ModoSimulacao;
_BUR_LOCAL plcbit LigaNivel;
_BUR_LOCAL plcbit LigaTemp;
