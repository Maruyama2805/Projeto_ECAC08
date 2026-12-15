# Sistema de Controle PID e Supervisão Industrial — Planta Piloto LCPIC (ECAC08)

Projeto final desenvolvido para a disciplina **ECAC08** da **Universidade Federal de Itajubá (UNIFEI)**, consistindo no desenvolvimento, implementação e validação prática de um sistema de automação, controle em malha fechada e supervisão industrial para a planta didática de nível e temperatura do **Laboratório de Controle de Processos Industriais e Computação (LCPIC)**.

---

## Autores

* **Gabriel Yudi Maruyama de Resende** — Matrícula: `2022006541`
* **Breno Paiola Zanarelli** — Matrícula: `2023001951`

---

## Arquitetura e Tecnologias Utilizadas

* **Controlador Lógico Programável (CLP):** B&R X20CP0483 (com fonte X20PS9600 e módulos analógicos/digitais da linha X20)
* **Ambiente de Desenvolvimento do CLP:** B&R Automation Studio (linguagem **Structured Text — ST**)
* **Biblioteca de Controle:** `MTBasics` (blocos funcionais PID `Controle_Nivel` e `Controle_Temp`)
* **Protocolo de Comunicação Industrial:** OPC UA (TCP porta `4840`)
* **Sistema Supervisório (IHM):** Elipse E3

---

## Escopo e Intertravamentos de Segurança

O sistema opera duas malhas de controle PID independentes com rigorosos intertravamentos de segurança implementados na rotina cíclica do CLP:

1. **Controle de Nível:** Regulação da coluna de água no tanque ($0\text{ a }30\text{ cm}$) atuando sobre um inversor de frequência acoplado à bomba hidráulica ($0\text{ a }10\text{ V}$).
2. **Controle de Temperatura:** Regulação térmica da água atuando sobre uma chave estática de potência conectada à resistência de aquecimento ($0\text{ a }20\text{ mA}$).
3. **Proteção Contra Transbordamento:** Desligamento automático da bomba hidráulica caso o nível atinja ou ultrapasse **$25\text{ cm}$**.
4. **Intertravamento Térmico por Nível Mínimo:** O acionamento do aquecimento só é habilitado quando o nível de água for igual ou superior a **$12\text{ cm}$** (garantindo a submersão da resistência) e com a bomba desligada (`NOT HabilitaInversor`).
5. **Limite Superior de Temperatura:** Bloqueio automático do aquecimento ao atingir o limiar de segurança configurado ($45\,^\circ\text{C}$ nos testes em bancada / teto máximo de projeto em $50\,^\circ\text{C}$).
6. **Parada de Emergência (`BotaoEmergencia`) e Contator Geral (`ContatorGeral`):** Corte imediato de todas as saídas físicas e desligamento das malhas de controle.

---

## Modelagem Matemática e Calibração

### Funções de Transferência da Planta
* **Malha de Nível** (Tensão do inversor $U_{\text{inv}}(s)$ em $\text{V}$ $\rightarrow$ Nível $H(s)$ em $\text{cm}$):
  $$G_{\text{nível}}(s) = \frac{H(s)}{U_{\text{inv}}(s)} = \frac{2{,}549}{151s + 1}$$

* **Malha de Temperatura** (Corrente PWM $I_{\text{pwm}}(s)$ em $\text{mA}$ $\rightarrow$ Temperatura $T(s)$ em $^\circ\text{C}$):
  $$G_{\text{temp}}(s) = \frac{T(s)}{I_{\text{pwm}}(s)} = \frac{19{,}56}{6173s + 1}$$

### Equações de Escalonamento Analógico
A partir das curvas de regressão linear obtidas dos dados experimentais de calibração disponibilizados na disciplina (com ajuste da temperatura restrito à faixa linear de $32\,^\circ\text{C}$ a $42\,^\circ\text{C}$):

| Variável CLP | Tipo | Faixa | Equação de Conversão |
| :--- | :--- | :--- | :--- |
| `SensorNivel_I` | Entrada Analógica (`INT`) | $0\text{--}30\text{ cm}$ | $\text{Nível}_{\text{cm}} = (8{,}93 \times 10^{-4} \cdot \texttt{SensorNivel\_I}) + 0{,}183$ |
| `TemperaturaDaAgua_I` | Entrada Analógica (`INT`) | $0\text{--}45\,^\circ\text{C}$ | $\text{Temp}_{^\circ\text{C}} = (5{,}03 \times 10^{-3} \cdot \texttt{TemperaturaDaAgua\_I}) - 15{,}2$ |
| `ComandoInversor_R` | Saída Analógica (`REAL`) | $0\text{--}10\text{ V}$ | $\texttt{ComandoInversor\_I} = \text{REAL\_TO\_INT}(3276{,}7 \cdot \texttt{ComandoInversor\_R})$ |
| `ChaveEstaticaPWM_R` | Saída Analógica (`REAL`) | $0\text{--}20\text{ mA}$ | $\texttt{ChaveEstaticaPWM\_I} = \text{REAL\_TO\_INT}(1638{,}35 \cdot \texttt{ChaveEstaticaPWM\_R})$ |

---

## Estrutura do Projeto no Repositório

```text
├── AutomationStudio/          # Projeto completo do CLP B&R X20CP0483 (código ST, OpcUaMap.uad e hardware)
├── ElipseE3/                  # Aplicação supervisória (.prj / .dom) com as 3 telas e Driver OPC UA
├── Docs/                      # Relatório técnico em LaTeX, curvas de calibração e documentação
└── README.md                  # Documentação geral do repositório
```

---

## Como Executar o Projeto

### 1. Controlador Lógico Programável (B&R Automation Studio)
1. Abra o arquivo de projeto `.apj` no **B&R Automation Studio**.
2. Na rotina `PROGRAM _INIT`, configure o modo de operação desejado:
   * `ModoSimulacao := TRUE;` para testar com os modelos matemáticos discretizados no simulador **ARsim** (`127.0.0.1`).
   * `ModoSimulacao := FALSE;` para operar diretamente com os sensores e atuadores físicos da bancada do LCPIC (`10.0.0.3`).
3. Compile o projeto (**Build / F7**) e transfira para o alvo (**Transfer**).
   * *Nota:* Ao conectar na bancada física, utilize **Identify hardware configuration online** para sincronizar os cartões físicos de I/O do rack.

### 2. Sistema Supervisório (Elipse E3)
1. Abra o projeto no **Elipse E3 Studio**.
2. Nas propriedades do driver **OPC UA** (`DriverUA1`), aponte a URL do endpoint para:
   * `opc.tcp://127.0.0.1:4840` (simulação local) ou `opc.tcp://10.0.0.3:4840` (CLP físico).
3. Execute o **E3 Viewer / Domain** para navegar entre as **3 telas desenvolvidas**:
   * **Tela Operativa / Inicial:** Acionamento do `ContatorGeral`, `BotaoEmergencia` e navegação.
   * **Tela de Nível:** Monitoramento em tempo real da altura de água, setpoint e histórico (`E3Chart`).
   * **Tela de Temperatura:** Monitoramento térmico da água, setpoint, estado da resistência e alarmes.

---

## Resultados e Observações Técnicas

* **Controle em Malha Fechada:** Os controladores PID da biblioteca `MTBasics` estabilizaram com sucesso ambas as variáveis na planta física do LCPIC durante a apresentação prática, respeitando todos os limites de segurança. Observou-se apenas que o ganho integral ($K_i = K_p / T_i$) apresentou intensidade reduzida diante das perdas reais da bancada, resultando em valores de regime permanente ligeiramente abaixo dos setpoints.
* **Comunicação OPC UA:** A leitura em tempo real entre o CLP B&R e o Elipse E3 operou com sucesso (qualidade `192`), refletindo instantaneamente na IHM as variações físicas da bancada. Como melhoria futura, resta finalizar a configuração de escrita remota no cliente OPC UA do Elipse E3 (`WriteValueMode = wvmValueOnly` e controle de acesso `UserRoleSystem`) para habilitar o envio de setpoints diretamente pela IHM sem depender da *Watch Window* do Automation Studio.