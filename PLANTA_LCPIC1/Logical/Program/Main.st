PROGRAM _INIT
	// Controle PID de nível
	Controle_Nivel.PIDParameters.Gain := 2.0;
	// [AJUSTE] Como a planta agora é integradora, um tempo integral maior evita overshoot/oscilação
	Controle_Nivel.PIDParameters.IntegrationTime := 50.0; 
	Controle_Nivel.PIDParameters.DerivativeTime := 0;
	Controle_Nivel.PIDParameters.FilterTime := 0;
	Controle_Nivel.MinOut := 0;
	Controle_Nivel.MaxOut := 10;
	Controle_Nivel.Enable := TRUE;

	// Atuador do nível (inversor da bomba)
	ComandoInversor_I := 0;
	ComandoInversor_R := 0;
	LigaNivel := FALSE;

	// Controle PID de temperatura
	Controle_Temp.PIDParameters.Gain := 600;
	Controle_Temp.PIDParameters.IntegrationTime := 600/0.1418;
	Controle_Temp.PIDParameters.DerivativeTime := 0;
	Controle_Temp.PIDParameters.FilterTime := 0;
	Controle_Temp.MinOut := 0;
	Controle_Temp.MaxOut := 20;
	Controle_Temp.Enable := TRUE;

	// Atuador da temperatura (resistência)
	ChaveEstaticaPWM_R := 0;
	ChaveEstaticaPWM_I := 0;
	LigaTemp := FALSE;

	// --- PARÂMETROS DA SIMULAÇÃO DA PLANTA ---
	ModoSimulacao := FALSE;      // TRUE = usa G(s) virtual | FALSE = usa sensores físicos
	Ts := 0.1;                   // Tempo de ciclo da task em segundos (AJUSTE CONFORME SUA TASK: ex: 0.1 para 100ms)
	Nivel_Simulado_R := 0.0;     // Tanque começa vazio (0 cm)
	Temp_Simulada_R := 25.0;     // Água começa em temperatura ambiente (25 °C)
	ContatorGeral := TRUE;       // Habilitado para facilitar o teste
END_PROGRAM

PROGRAM _CYCLIC

	// 1. LEITURA DOS SENSORES (FÍSICO OU SIMULADO)
	IF ModoSimulacao THEN
		SensorNivel_R := Nivel_Simulado_R;
		TemperaturaDaAgua_R := Temp_Simulada_R;
		// [AJUSTE] Removida a atribuição redundante de ComandoInversor_R aqui
	ELSE
		// Conversão de nível INT -> REAL "(8.93*10^-4*SensorNivel_I)+0.183", 0 a 30cm
		SensorNivel_R := ((8.93*0.0001)*(INT_TO_REAL(SensorNivel_I)))+0.183;
		// Conversão de temp. INT -> REAL "(5.03*10^-3*TemperaturaDaAgua_I)-15.2", 0 a 45ºC
		TemperaturaDaAgua_R := ((5.03*0.001)*(INT_TO_REAL(TemperaturaDaAgua_I)))-15.2;
	END_IF;

	// 2. LÓGICA DE SEGURANÇA E CONTROLE PID
	IF BotaoEmergencia THEN
		LigaNivel := FALSE;
		LigaTemp := FALSE;
		HabilitaInversor := FALSE;
		ChaveEstaticaPWM_R := 0;
	ELSE
		IF ContatorGeral THEN
			// Controle de Nível -----------------------------------------------------------------
			IF LigaNivel AND SensorNivel_R < 25 THEN
				HabilitaInversor := TRUE;
				Controle_Nivel.SetValue := SetpointNivel_R;
				Controle_Nivel.ActValue := SensorNivel_R;
				Controle_Nivel();
				IF ModoSimulacao THEN 
					ComandoInversor_R := Controle_Nivel.Out;
				ELSE 
					ComandoInversor_R := Controle_Nivel.Out + 11000;
				END_IF
			ELSE
				HabilitaInversor := FALSE;
				ComandoInversor_R := 0;
			END_IF;

			// Controle de Temperatura -----------------------------------------------------------
			IF (LigaTemp AND SensorNivel_R >= 12 AND TemperaturaDaAgua_R < 45 AND NOT HabilitaInversor) THEN
				Controle_Temp.SetValue := SetpointTemp_R;
				Controle_Temp.ActValue := TemperaturaDaAgua_R;
				Controle_Temp();
				ChaveEstaticaPWM_R := Controle_Temp.Out;
			ELSE
				ChaveEstaticaPWM_R := 0;
			END_IF;
		ELSE
			HabilitaInversor   := FALSE;
			ComandoInversor_R  := 0.0;
			ChaveEstaticaPWM_R := 0.0;
		END_IF;
	END_IF;

	// 3. SIMULAÇÃO DINÂMICA DAS FUNÇÕES DE TRANSFERÊNCIA G(s)
	IF ModoSimulacao THEN
		// [AJUSTE] Processo de Nível Integrador: G(s) = 0.01688 / s
		// Quando ComandoInversor_R = 0, o nível permanece estático (tanque sem vazamento).
		Nivel_Simulado_R := Nivel_Simulado_R + (0.01688 * Ts * ComandoInversor_R);
		
		// Limite físico simulado do tanque (evita valores negativos ou transbordo infinito)
		IF Nivel_Simulado_R > 30.0 THEN
			Nivel_Simulado_R := 30.0;
		ELSIF Nivel_Simulado_R < 0.0 THEN
			Nivel_Simulado_R := 0.0;
		END_IF;

		// Processo de Temperatura: G(s) = 19.56 / (6173s + 1) | Entrada: ChaveEstaticaPWM_R (0 a 20mA)
		// Considera 25°C como temperatura ambiente base quando corrente = 0 mA
		Temp_Simulada_R := ((6173.0 * Temp_Simulada_R) + ((25.0 + (19.56 * ChaveEstaticaPWM_R)) * Ts)) / (6173.0 + Ts);
	END_IF;

	// 4. CONVERSÃO PARA SAÍDAS ANALÓGICAS (INT)
	SetpointNivel_I := REAL_TO_INT(1092.23*SetpointNivel_R);
	ComandoInversor_I := REAL_TO_INT(3276.7*ComandoInversor_R);   // 0 a 10 V -> 0 a 32767
	SetpointTemp_I := REAL_TO_INT(728.15*SetpointTemp_R);
	ChaveEstaticaPWM_I := REAL_TO_INT(1638.35*ChaveEstaticaPWM_R); // 0 a 20 mA -> 0 a 32767

END_PROGRAM

PROGRAM _EXIT
END_PROGRAM