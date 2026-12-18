/*
  ============================================================
   Firmware del manipulador 4 GDL  -  NodeMCU ESP8266
  ============================================================
  Mueve las 5 articulaciones con movimientos suaves (aceleracion y
  frenado) y recibe ordenes de dos formas, a la vez:
    1) Por USB (Monitor Serie o la pagina Web/interfaz_robot.html en Chrome/Edge)
    2) Por WiFi: el NodeMCU crea la red "Robot4GDL"; conectate y abre
       http://192.168.4.1  (no necesita internet ni router)

  Cableado (el mismo del instructivo de armado y de las pruebas):
    J2 hombro MG99  -> D1      J3 codo MG99   -> D2
    J4 muneca MG90S -> D3      Pinza SG90     -> D4
    J1 base 28BYJ-48 + ULN2003: IN1 D5, IN2 D6, IN3 D7, IN4 D0

  ANGULOS: todos se dan en grados RESPECTO A LA POSE DE INICIO.
    0 = pose de inicio (servo en 90 grados, base donde estaba al encender).
    Rango normal -90 .. +90.
    Pinza: 0 = abierta, 100 = cerrada (en %).

  IMPORTANTE AL ENCENDER: los servos saltan a la pose de inicio y la base
  toma como cero la posicion en la que este. Pon el brazo en la pose de
  inicio (o cerca) antes de dar energia.

  Ordenes (una por linea; tambien se pueden separar con ';'):
    J1 30        mueve J1 a +30 grados (J1..J4)
    P 80         pinza al 80 % (0 abierta, 100 cerrada)
    M 0 10 -20 5 50   mueve J1 J2 J3 J4 y pinza a la vez; llegan juntos
                      (la pinza es opcional)
    X 200 90 60 -90   lleva la PUNTA DE LA PINZA al punto x y z (mm, desde el
                      centro de la base a nivel de la mesa) con la pinza a -90
                      grados (hacia abajo). La inclinacion es opcional.
    V 50         velocidad al 50 % (10..100)
    H            vuelve a la pose de inicio (todo a 0)
    S            PARADA: se detiene donde esta
    R            suelta todo (servos sin senal, bobinas apagadas)
    Z            la posicion actual de la base pasa a ser su cero
    ?            estado
    A            ayuda
    C 1 / C 0    activa / apaga el control PID (necesita sensor, ver PID_SENSOR)
    K 0.5 2 0.02 ganancias Kp Ki Kd del PID
    L            lee los sensores (ADC) para calibrar
    Q 20         escalon: J2 salta de golpe a 20 grados (prueba del PID)
    T 20         manda el estado cada 20 ms (para graficar); T 0 lo apaga
  Cada orden responde con una linea de estado:
    E j1 j2 j3 j4 pinza moviendo velocidad suelto pid medJ2 medJ3 corrJ2 corrJ3 ms
  Las lineas que empiezan con '#' son mensajes informativos.
*/

#include <Servo.h>

// ============================================================
//  1. CALIBRACION  (copia aqui lo que anotaste en las pruebas)
// ============================================================

// --- Servos J2, J3, J4 ---
struct ConfServo {
  uint8_t pin;
  int   pulsoMin;   // us para 0 grados del servo   (PULSO_MIN de la prueba)
  int   pulsoMax;   // us para 180 grados del servo (PULSO_MAX de la prueba)
  bool  invertir;   // true si al pedir + gira al reves de lo que muestra la interfaz
  float ajuste;     // grados de correccion si en 0 la pieza no queda bien alineada
  float limMin;     // limite inferior (grados respecto al inicio)
  float limMax;     // limite superior
  float velMax;     // grados por segundo al 100 % de velocidad
};

ConfServo CONF[3] = {
  //  pin  PULSO_MIN PULSO_MAX invertir ajuste  lim-  lim+  vel
  {   D1,    500,     2400,    true,    0.0,  -90,   90,   60 },  // J2 hombro MG99 (invertido para que coincida con la vista)
  {   D2,    500,     2400,    true,    0.0,  -90,   90,   70 },  // J3 codo MG99 (invertido para que coincida con la vista)
  {   D3,    500,     2400,    true,    0.0,  -90,   90,   90 },  // J4 muneca MG90S (invertido para que coincida con la vista)
};

// --- Pinza SG90 ---
const uint8_t PIN_PINZA        = D4;
const int     PINZA_PULSO_MIN  = 500;
const int     PINZA_PULSO_MAX  = 2400;
const float   PINZA_ABIERTA    = 50;    // angulo del SERVO con la pinza abierta (0 %)
const float   PINZA_CERRADA    = 180;   // angulo del SERVO con la pinza cerrada (100 %)
const float   PINZA_VEL        = 150;   // % por segundo
const float   PINZA_INICIO     = 0;     // % al encender (0 = abierta)

// --- Base J1: stepper 28BYJ-48 + ULN2003 ---
const uint8_t PINES_J1[4]   = {D5, D6, D7, D0};   // IN1..IN4
const long    PASOS_VUELTA  = 4096;   // medios pasos por vuelta (algunos 4076)
const bool    J1_INVERTIR   = true;    // invertido para que coincida con la vista
const float   J1_LIM_MIN    = -90;
const float   J1_LIM_MAX    = 90;
const unsigned long J1_US_PASO_MIN = 1100; // us minimos entre medios pasos
const float   J1_VEL        = 55;     // grados por segundo al 100 % (no pasar de ~65)
const bool    APAGAR_BOBINAS = true;  // apaga el stepper quieto (no se calienta)

// --- WiFi ---
#define USAR_WIFI 1            // pon 0 si solo vas a usar el USB
const char* WIFI_NOMBRE = "Robot4GDL";
const char* WIFI_CLAVE  = "robot1234";   // minimo 8 caracteres

// --- Control PID (lazo externo con un sensor del angulo real) ---
// Los servos no dicen donde estan. Con un potenciometro en el eje de la
// articulacion medimos el angulo real y el PID corrige lo que el servo
// no alcanza (por ejemplo, cuando el peso del brazo lo hace ceder).
//   0 = sin sensor (PID apagado)
//   1 = potenciometro de J2 (hombro) directo a A0
//   2 = multiplexor 74HC4051: J2 en Y0, J3 en Y1, selector S0 en D8, salida a A0
//       (el mismo conexionado del laboratorio de dinamica)
#define PID_SENSOR 1   // elegido: potenciometro externo en el hombro (J2) a A0
// Calibracion con la orden L: lectura del ADC con la articulacion en -40 y en +40 grados
int   CAL_ADC_M40[2] = {300, 300};   // {J2, J3}
int   CAL_ADC_P40[2] = {720, 720};   // {J2, J3}
float PID_KP = 0.5;                  // grados de correccion por grado de error
float PID_KI = 2.0;                  // por grado*segundo de error acumulado
float PID_KD = 0.02;                 // por grado/segundo de cambio de la medida
const float PID_CORR_MAX = 15;       // correccion maxima (grados) para no forzar el servo

// ============================================================
//  2. MOTOR DE MOVIMIENTO  (no hace falta tocar de aqui abajo)
// ============================================================

#if USAR_WIFI
  #include <ESP8266WiFi.h>
  #include <ESP8266WebServer.h>
  #include "interfaz_html.h"
  ESP8266WebServer web(80);
#endif

const int N = 5;              // 0=J1 1=J2 2=J3 3=J4 4=pinza
const float ACEL_FACTOR = 3;  // aceleracion = velocidad * 3 (llega a tope en 1/3 s)

float pos[N];       // posicion comandada actual
float dest[N];      // destino
float vel[N];       // velocidad actual (con signo)
float vLim[N];      // velocidad limite del movimiento en curso
float aLim[N];      // aceleracion limite del movimiento en curso
float velPct = 60;  // velocidad general en %
bool  suelto = false;

Servo servos[4];    // 0..2 = J2..J4, 3 = pinza
int   ultimoPulso[4] = {-1, -1, -1, -1};

long  pasoJ1 = 0;           // medios pasos actuales del stepper
int   faseJ1 = 0;
bool  bobinasOn = false;
unsigned long tUltPaso = 0, tQuietoJ1 = 0, tUltTick = 0;

const uint8_t SECUENCIA[8][4] = {
  {1,0,0,0},{1,1,0,0},{0,1,0,0},{0,1,1,0},
  {0,0,1,0},{0,0,1,1},{0,0,0,1},{1,0,0,1}
};

float velBase(int i) {
  if (i == 0) return J1_VEL;
  if (i == 4) return PINZA_VEL;
  return CONF[i - 1].velMax;
}
float limMin(int i) { return i == 0 ? J1_LIM_MIN : (i == 4 ? 0   : CONF[i - 1].limMin); }
float limMax(int i) { return i == 0 ? J1_LIM_MAX : (i == 4 ? 100 : CONF[i - 1].limMax); }

bool moviendo() {
  for (int i = 0; i < N; i++)
    if (fabs(dest[i] - pos[i]) > 0.01 || vel[i] != 0) return true;
  long objetivo = lround((J1_INVERTIR ? -pos[0] : pos[0]) * PASOS_VUELTA / 360.0);
  return objetivo != pasoJ1;
}

// ---------- salidas ----------
void escribirServo(int k, float anguloServo, int pMin, int pMax, uint8_t pin) {
  anguloServo = constrain(anguloServo, 0.0f, 180.0f);
  int us = lround(pMin + (pMax - pMin) * anguloServo / 180.0);
  if (!servos[k].attached()) { servos[k].attach(pin, pMin, pMax); ultimoPulso[k] = -1; }
  if (us != ultimoPulso[k]) { servos[k].writeMicroseconds(us); ultimoPulso[k] = us; }
}

// ---------- PID ----------
const int NPID = PID_SENSOR == 2 ? 2 : (PID_SENSOR == 1 ? 1 : 0);
bool  pidOn = false;
float med[2] = {NAN, NAN}, corr[2] = {0, 0}, integ[2] = {0, 0}, dFilt[2] = {0, 0}, medAnt[2] = {0, 0};
int   adcRaw[2] = {-1, -1};
unsigned long tUltPid = 0, tUltStream = 0, streamMs = 0;

int leerAdc(int k) {
#if PID_SENSOR == 2
  digitalWrite(D8, k ? HIGH : LOW);
  delayMicroseconds(60);
#endif
  long s = 0;
  for (int i = 0; i < 4; i++) s += analogRead(A0);
  return s / 4;
}

void leerSensores() {
  for (int k = 0; k < NPID; k++) {
    adcRaw[k] = leerAdc(k);
    float a = -40 + 80.0 * (adcRaw[k] - CAL_ADC_M40[k]) / (float)(CAL_ADC_P40[k] - CAL_ADC_M40[k]);
    med[k] = isnan(med[k]) ? a : med[k] + 0.4 * (a - med[k]);   // filtro pasa bajos
  }
}

// u = Kp*e + Ki*integral(e) + Kd*d(medida)/dt ; se suma al angulo que se manda al servo
void pidPaso(float dt) {
  for (int k = 0; k < NPID; k++) {
    float d = -(med[k] - medAnt[k]) / dt;          // derivada de la medida (no de la referencia)
    medAnt[k] = med[k];
    dFilt[k] += 0.3 * (d - dFilt[k]);
    if (!pidOn || suelto) { corr[k] = 0; integ[k] = 0; continue; }
    float e = pos[k + 1] - med[k];
    float u = PID_KP * e + PID_KI * integ[k] + PID_KD * dFilt[k];
    // anti-windup: solo integra si la salida no esta saturada o si integrar la saca de la saturacion
    if (fabs(u) < PID_CORR_MAX || (u > 0) != (e > 0)) integ[k] += e * dt;
    if (PID_KI > 0) integ[k] = constrain(integ[k], -PID_CORR_MAX / PID_KI, PID_CORR_MAX / PID_KI);
    corr[k] = constrain(PID_KP * e + PID_KI * integ[k] + PID_KD * dFilt[k], -PID_CORR_MAX, PID_CORR_MAX);
  }
}

void actualizarServos() {
  if (suelto) return;
  for (int j = 0; j < 3; j++) {
    const ConfServo &c = CONF[j];
    float q = pos[j + 1] + (j < 2 ? corr[j] : 0);   // referencia + correccion del PID
    float a = 90 + (c.invertir ? -1 : 1) * (q + c.ajuste);
    escribirServo(j, a, c.pulsoMin, c.pulsoMax, c.pin);
  }
  float aP = PINZA_ABIERTA + (PINZA_CERRADA - PINZA_ABIERTA) * pos[4] / 100.0;
  escribirServo(3, aP, PINZA_PULSO_MIN, PINZA_PULSO_MAX, PIN_PINZA);
}

void bobinas(int f) {
  for (int i = 0; i < 4; i++) digitalWrite(PINES_J1[i], SECUENCIA[f][i] ? HIGH : LOW);
  bobinasOn = true;
}
void apagarBobinas() {
  for (int i = 0; i < 4; i++) digitalWrite(PINES_J1[i], LOW);
  bobinasOn = false;
}

void actualizarStepper() {
  if (suelto) return;
  long objetivo = lround((J1_INVERTIR ? -pos[0] : pos[0]) * PASOS_VUELTA / 360.0);
  unsigned long ahora = micros();
  if (objetivo != pasoJ1) {
    if (!bobinasOn) { bobinas(faseJ1); tUltPaso = ahora; return; }  // energiza antes de girar
    if (ahora - tUltPaso >= J1_US_PASO_MIN) {
      int dir = (objetivo > pasoJ1) ? 1 : -1;
      faseJ1 = (faseJ1 + dir + 8) % 8;
      pasoJ1 += dir;
      bobinas(faseJ1);
      tUltPaso = ahora;
    }
    tQuietoJ1 = millis();
  } else if (APAGAR_BOBINAS && bobinasOn && millis() - tQuietoJ1 > 400) {
    apagarBobinas();
  }
}

// ---------- perfil de velocidad (acelera, crucero, frena) ----------
void tick(float dt) {
  for (int i = 0; i < N; i++) {
    float d = dest[i] - pos[i];
    float dist = fabs(d);
    if (dist < 0.01 && fabs(vel[i]) < 0.5) { pos[i] = dest[i]; vel[i] = 0; continue; }
    float dir = d > 0 ? 1 : -1;
    float vDeseada = dir * min(vLim[i], sqrtf(2 * aLim[i] * dist));
    float dv = aLim[i] * dt;
    if (vel[i] < vDeseada) vel[i] = min(vel[i] + dv, vDeseada);
    else                   vel[i] = max(vel[i] - dv, vDeseada);
    pos[i] += vel[i] * dt;
    if ((dest[i] - pos[i]) * dir <= 0) { pos[i] = dest[i]; vel[i] = 0; }
  }
}

// Fija destinos. coord = true -> todas las articulaciones llegan a la vez
// ---------- Zona prohibida: soporte del potenciometro del hombro ----------
// Con el potenciometro montado (PID_SENSOR > 0), el antebrazo y la mano no
// pueden bajar junto al hombro: chocarian con el soporte. Se revisa en el
// plano del brazo (r, z) con un margen por el grosor de las piezas.
Print *salida = &Serial;
bool chocaSoporte(const float *q) {
#if PID_SENSOR > 0
  const float G = PI / 180.0;
  float t2 = (90 + q[1]) * G, t3 = t2 + (-90 + q[2]) * G, t4 = t3 + (-90 + q[3]) * G;
  float ex = 150 * cosf(t2), ez = 100 + 150 * sinf(t2);
  float wx = ex + 130 * cosf(t3), wz = ez + 130 * sinf(t3);
  float px = wx + 122 * cosf(t4), pz = wz + 122 * sinf(t4);
  for (int k = 0; k <= 20; k++) {
    float f = k / 20.0;
    float ax = ex + (wx - ex) * f, az = ez + (wz - ez) * f;
    float bx = wx + (px - wx) * f, bz = wz + (pz - wz) * f;
    if ((fabs(ax) < 26 && az < 125) || (fabs(bx) < 26 && bz < 125)) return true;
  }
#endif
  return false;
}

void mover(const float *nuevo, const bool *usar, bool coord) {
  float antes[N];
  for (int i = 0; i < N; i++) antes[i] = dest[i];
  float t[N], tMax = 0;
  for (int i = 0; i < N; i++) if (usar[i]) dest[i] = constrain(nuevo[i], limMin(i), limMax(i));
  if (chocaSoporte(dest)) {
    for (int i = 0; i < N; i++) dest[i] = antes[i];
    salida->println(F("# ERR esa pose choca con el soporte del potenciometro; no se mueve"));
    return;
  }
  if (suelto) {           // al volver de "R" los servos retoman la ultima posicion
    suelto = false;
    salida->println(F("# Servos activados de nuevo"));
  }
  for (int i = 0; i < N; i++) {
    if (!usar[i]) continue;
    if (dest[i] != nuevo[i]) {
      salida->print(F("# Limitado ")); salida->print(i == 4 ? "P" : "J");
      if (i < 4) salida->print(i + 1);
      salida->print(F(" a ")); salida->println(dest[i], 1);
    }
    float v = velBase(i) * velPct / 100.0;
    t[i] = fabs(dest[i] - pos[i]) / v;
    if (t[i] > tMax) tMax = t[i];
  }
  for (int i = 0; i < N; i++) {
    if (!usar[i]) continue;
    float v = velBase(i) * velPct / 100.0;
    float k = (coord && tMax > 0) ? max(t[i] / tMax, 0.02f) : 1.0f;
    vLim[i] = v * k;
    aLim[i] = v * ACEL_FACTOR * k;
  }
}

void parar() {
  for (int i = 0; i < N; i++) { dest[i] = pos[i]; vel[i] = 0; }
}

void soltar() {
  parar();
  for (int k = 0; k < 4; k++) if (servos[k].attached()) servos[k].detach();
  apagarBobinas();
  suelto = true;
}

// ---------- ordenes ----------
String estado() {
  String s = "E";
  for (int i = 0; i < N; i++) { s += ' '; s += String(pos[i], 1); }
  s += moviendo() ? " 1 " : " 0 ";
  s += String((int)velPct);
  s += suelto ? " 1" : " 0";
  s += pidOn ? " 1" : " 0";                       // E ... pid m2 m3 c2 c3 t
  for (int k = 0; k < 2; k++) { s += ' '; if (k < NPID && !isnan(med[k])) s += String(med[k], 1); else s += '-'; }
  for (int k = 0; k < 2; k++) { s += ' '; s += String(corr[k], 1); }
  s += ' '; s += String(millis());
  return s;
}

void ayuda(Print &o) {
  o.println(F("# == Manipulador 4 GDL =="));
  o.println(F("# J1..J4 <grados> | P <0-100> | M j1 j2 j3 j4 [p] | V <10-100>"));
  o.println(F("# X x y z [incl]: punta de la pinza a ese punto (mm; incl -90 = hacia abajo)"));
  o.println(F("# H inicio | S parar | R soltar | Z cero base | ? estado"));
  o.println(F("# PID: C 1/0 activar | K kp ki kd | L leer sensores | Q escalon J2 | T ms enviar estado cada ms (0 apaga)"));
}

// Lee numeros separados por espacios o comas
int leerNumeros(const String &s, float *out, int maxN) {
  int n = 0, i = 0, L = s.length();
  while (i < L && n < maxN) {
    while (i < L && (s[i] == ' ' || s[i] == ',' || s[i] == '\t')) i++;
    if (i >= L) break;
    int j = i;
    while (j < L && s[j] != ' ' && s[j] != ',' && s[j] != '\t') j++;
    out[n++] = s.substring(i, j).toFloat();
    i = j;
  }
  return n;
}

// ---------- Cinematica inversa (tabla DH: ver Docs/poster_A0.pdf) ----------
//  i  theta      d     a    alpha
//  1  q1 + 0     100   0    90
//  2  q2 + 90    0     150  0
//  3  q3 - 90    0     130  0
//  4  q4 - 90    -90   122  0    (la pinza va corrida 90 mm al costado del brazo)
// Coordenadas en mm desde el centro de la base, a nivel de la mesa.
const float DH_D1 = 100, DH_A2 = 150, DH_A3 = 130, DH_A4 = 122, DH_D4 = -90;
const float TH_INICIO[4] = {0, 90, -90, -90};

float normalizar(float a) { while (a > 180) a -= 360; while (a < -180) a += 360; return a; }

// Devuelve true y llena q[0..3] (grados desde el inicio); si no, explica por que
bool cinematicaInversa(float x, float y, float z, float incl, float *q, Print &o) {
  const float E = -DH_D4, R2D = 180.0 / PI;
  float rho2 = x * x + y * y;
  if (rho2 < E * E) { o.println(F("# ERR fuera de alcance: muy cerca del eje de la base")); return false; }
  float rr = sqrtf(rho2 - E * E), phi = incl / R2D;
  bool alcanza = false, hay = false, choque = false; float mejor = 1e9;
  for (int lado = 0; lado < 2; lado++) {                 // brazo hacia adelante o hacia atras
    float r = lado == 0 ? rr : -rr;
    float t1 = atan2f(y, x) - atan2f(E, r);
    float rw = r - DH_A4 * cosf(phi), zw = z - DH_D1 - DH_A4 * sinf(phi);
    float c3 = (rw * rw + zw * zw - DH_A2 * DH_A2 - DH_A3 * DH_A3) / (2 * DH_A2 * DH_A3);
    if (c3 > 1.0001 || c3 < -1.0001) continue;
    alcanza = true;
    c3 = constrain(c3, -1.0f, 1.0f);
    for (int sg = -1; sg <= 1; sg += 2) {                // codo arriba o codo abajo
      float t3 = sg * acosf(c3);
      float t2 = atan2f(zw, rw) - atan2f(DH_A3 * sinf(t3), DH_A2 + DH_A3 * cosf(t3));
      float t4 = phi - t2 - t3;
      float th[4] = {t1, t2, t3, t4}, cand[4], costo = 0; bool ok = true;
      for (int i = 0; i < 4; i++) {
        cand[i] = normalizar(th[i] * R2D - TH_INICIO[i]);
        if (cand[i] < limMin(i) - 0.05 || cand[i] > limMax(i) + 0.05) ok = false;
        costo += fabs(cand[i] - dest[i]);
      }
      if (ok && chocaSoporte(cand)) { ok = false; choque = true; }
      if (ok && costo < mejor) { mejor = costo; hay = true; for (int i = 0; i < 4; i++) q[i] = cand[i]; }
    }
  }
  if (!alcanza) { o.println(F("# ERR fuera de alcance: demasiado lejos o cerca con esa inclinacion")); return false; }
  if (!hay && choque) { o.println(F("# ERR para llegar ahi el brazo chocaria con el soporte del potenciometro")); return false; }
  if (!hay)     { o.println(F("# ERR alguna articulacion pasaria de su limite; prueba otra inclinacion")); return false; }
  return true;
}

// Ejecuta una orden; devuelve false si no se entiende
bool ejecutar(String cmd, Print &o) {
  cmd.trim();
  if (cmd.length() == 0) return true;
  char c = toupper(cmd[0]);
  float v[N]; bool usar[N] = {false, false, false, false, false};

  if (c == 'J' && cmd.length() >= 2 && cmd[1] >= '1' && cmd[1] <= '4') {
    int i = cmd[1] - '1';
    if (leerNumeros(cmd.substring(2), v, 1) < 1) return false;
    float nuevo[N]; nuevo[i] = v[0]; usar[i] = true;
    mover(nuevo, usar, false);
  }
  else if (c == 'P') {
    if (leerNumeros(cmd.substring(1), v, 1) < 1) return false;
    float nuevo[N]; nuevo[4] = v[0]; usar[4] = true;
    mover(nuevo, usar, false);
  }
  else if (c == 'M') {
    int n = leerNumeros(cmd.substring(1), v, N);
    if (n < 4) return false;
    for (int i = 0; i < n; i++) usar[i] = true;
    mover(v, usar, true);
  }
  else if (c == 'X') {                       // X x y z [inclinacion]: lleva la punta de la pinza a ese punto
    int n = leerNumeros(cmd.substring(1), v, 4);
    if (n < 3) return false;
    float q[N];
    if (cinematicaInversa(v[0], v[1], v[2], n > 3 ? v[3] : -90, q, o)) {
      o.print(F("# IK ->"));
      for (int i = 0; i < 4; i++) { o.print(' '); o.print(q[i], 1); }
      o.println();
      bool u[N] = {true, true, true, true, false};
      mover(q, u, true);
    }
  }
  else if (c == 'C') {
    if (leerNumeros(cmd.substring(1), v, 1) < 1) return false;
    if (v[0] != 0 && NPID == 0) { o.println(F("# ERR no hay sensor: pon PID_SENSOR en 1 o 2 y conecta el potenciometro")); return true; }
    pidOn = v[0] != 0;
    for (int k = 0; k < 2; k++) { integ[k] = 0; corr[k] = 0; }
    o.println(pidOn ? F("# PID activado") : F("# PID apagado"));
  }
  else if (c == 'K') {
    if (leerNumeros(cmd.substring(1), v, 3) < 3) return false;
    PID_KP = max(0.0f, v[0]); PID_KI = max(0.0f, v[1]); PID_KD = max(0.0f, v[2]);
    for (int k = 0; k < 2; k++) integ[k] = 0;
    o.print(F("# Ganancias Kp=")); o.print(PID_KP, 3); o.print(F(" Ki=")); o.print(PID_KI, 3); o.print(F(" Kd=")); o.println(PID_KD, 3);
  }
  else if (c == 'L') {
    if (NPID == 0) { o.println(F("# ERR no hay sensor (PID_SENSOR = 0)")); return true; }
    long acc[2] = {0, 0};
    for (int i = 0; i < 20; i++) for (int k = 0; k < NPID; k++) acc[k] += leerAdc(k);
    o.print(F("# ADC J2=")); o.print((int)(acc[0] / 20));
    if (NPID > 1) { o.print(F(" J3=")); o.print((int)(acc[1] / 20)); }
    o.println();
  }
  else if (c == 'Q') {                       // escalon: J2 salta de golpe al angulo (para probar el PID)
    if (leerNumeros(cmd.substring(1), v, 1) < 1) return false;
    float q[N]; for (int i = 0; i < N; i++) q[i] = dest[i];
    q[1] = constrain(v[0], limMin(1), limMax(1));
    if (chocaSoporte(q)) { o.println(F("# ERR esa pose choca con el soporte del potenciometro")); return true; }
    if (suelto) { suelto = false; }
    pos[1] = dest[1] = q[1]; vel[1] = 0;
  }
  else if (c == 'T') {
    if (leerNumeros(cmd.substring(1), v, 1) < 1) return false;
    streamMs = v[0] <= 0 ? 0 : max(20, (int)v[0]);
  }
  else if (c == 'V') {
    if (leerNumeros(cmd.substring(1), v, 1) < 1) return false;
    velPct = constrain(v[0], 10, 100);
  }
  else if (c == 'H') {
    float cero[N] = {0, 0, 0, 0, 0};
    bool u[N] = {true, true, true, true, false};
    mover(cero, u, true);
  }
  else if (c == 'S') parar();
  else if (c == 'R') { soltar(); o.println(F("# Suelto: el brazo puede caer, sostenlo")); }
  else if (c == 'Z') {
    parar(); pos[0] = dest[0] = 0; pasoJ1 = 0;
    o.println(F("# Cero de la base fijado aqui"));
  }
  else if (c == '?') { /* solo estado */ }
  else if (c == 'A') ayuda(o);
  else return false;
  return true;
}

void procesarLinea(const String &linea, Print &o) {
  int ini = 0;
  while (ini <= (int)linea.length()) {
    int fin = linea.indexOf(';', ini);
    if (fin < 0) fin = linea.length();
    String parte = linea.substring(ini, fin);
    salida = &o;
    bool bien = ejecutar(parte, o);
    salida = &Serial;
    if (!bien) { o.print(F("# ERR no entiendo: ")); o.println(parte); }
    ini = fin + 1;
  }
}

String bufSerie;
void leerSerie() {
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\n' || ch == '\r') {
      if (bufSerie.length()) {
        procesarLinea(bufSerie, Serial);
        Serial.println(estado());
        bufSerie = "";
      }
    } else if (bufSerie.length() < 120) bufSerie += ch;
  }
}

#if USAR_WIFI
// Respuesta de la pagina web: mensajes '#' + linea de estado
class Acumulador : public Print {
 public:
  String txt;
  size_t write(uint8_t b) override { txt += (char)b; return 1; }
};

void webOrden() {
  Acumulador a;
  if (web.hasArg("q")) procesarLinea(web.arg("q"), a);
  a.txt += estado();
  web.sendHeader("Access-Control-Allow-Origin", "*");
  web.sendHeader("Cache-Control", "no-store");
  web.send(200, "text/plain", a.txt);
}

void webPagina() {
  web.send_P(200, "text/html", INTERFAZ_HTML);
}
#endif

// ============================================================
void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 4; i++) { pinMode(PINES_J1[i], OUTPUT); digitalWrite(PINES_J1[i], LOW); }

  for (int i = 0; i < N; i++) { pos[i] = dest[i] = 0; vel[i] = 0; vLim[i] = velBase(i); aLim[i] = velBase(i) * ACEL_FACTOR; }
  pos[4] = dest[4] = PINZA_INICIO;
#if PID_SENSOR == 2
  pinMode(D8, OUTPUT); digitalWrite(D8, LOW);
#endif
  actualizarServos();        // los servos saltan a la pose de inicio

  delay(200);
  Serial.println();
  ayuda(Serial);

#if USAR_WIFI
  WiFi.mode(WIFI_AP);
  WiFi.softAP(WIFI_NOMBRE, WIFI_CLAVE);
  web.on("/", webPagina);
  web.on("/c", webOrden);
  web.onNotFound([]() { web.send(404, "text/plain", "no existe"); });
  web.begin();
  Serial.print(F("# WiFi: red ")); Serial.print(WIFI_NOMBRE);
  Serial.print(F("  ->  http://")); Serial.println(WiFi.softAPIP());
#endif
  Serial.println(F("# Listo"));
  Serial.println(estado());
  tUltTick = millis();
}

void loop() {
  leerSerie();
#if USAR_WIFI
  web.handleClient();
#endif
  unsigned long ahora = millis();
  if (ahora - tUltTick >= 10) {          // 100 veces por segundo
    float dt = min((ahora - tUltTick) / 1000.0, 0.05);
    tUltTick = ahora;
    if (!suelto) tick(dt);
    actualizarServos();
  }
  if (NPID > 0 && ahora - tUltPid >= 20) {   // PID a 50 Hz
    float dt = min((ahora - tUltPid) / 1000.0, 0.1);
    tUltPid = ahora;
    leerSensores();
    pidPaso(dt);
  }
  if (streamMs && ahora - tUltStream >= streamMs) { tUltStream = ahora; Serial.println(estado()); }
  actualizarStepper();
}
