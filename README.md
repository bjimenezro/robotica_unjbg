# Control del manipulador 4 GDL

# Autores
Benjhamy Enrri Jimenez Romero 2022-119048
Diego Alonso Gutierrez Mamani 2022-1190
Angel Ccopa Escobar           2022-1190
Josué Alanoca                 2022-1190
Marcos Huayna                 2022-1190

Brazo robótico de 4 grados de libertad más pinza, impreso en 3D y controlado desde una página web por USB o WiFi.

## Estructura

| Carpeta | Contenido |
|---|---|
| [`STL/`](STL/) | Piezas para imprimir en 3D: individuales, placas de impresión, horns opcionales y soporte del potenciómetro. Ver [`STL/LEEME.txt`](STL/LEEME.txt). |
| [`Web/`](Web/) | `interfaz_robot.html`: interfaz para la PC. Se abre con doble clic, no necesita internet ni instalar nada. |
| [`Firmware/`](Firmware/) | `robot_4gdl/robot_4gdl.ino`: programa final para el NodeMCU (mueve los 5 motores). `robot_4gdl/interfaz_html.h`: copia de la interfaz que el NodeMCU sirve por WiFi. |
| [`Docs/`](Docs/) | [Instructivo de armado](Docs/Instructivo_armado_manipulador_4GDL.pdf) (materiales y procedimiento), [paper](Docs/Paper_manipulador_4GDL.pdf), [póster](Docs/poster_A0.pdf) e imágenes. |
| [`Video/`](Video/) | [Video de demostración](https://drive.google.com/drive/folders/1FJ_EJNlO2-S26IoaIOu9OjX7kVNU_t8Z) (en Google Drive): robot real y pantalla de la computadora. |

Usa los mismos pines que el [instructivo de armado](Docs/Instructivo_armado_manipulador_4GDL.pdf) (sección 7) y las pruebas: J2 hombro D1, J3 codo D2, J4 muñeca D3, pinza D4 y stepper de la base en D5, D6, D7 y D0.

## 1. Cargar el programa

1. Abre `Firmware/robot_4gdl/robot_4gdl.ino` en Arduino IDE. Tienen que estar los dos archivos en la misma carpeta `robot_4gdl` (el IDE muestra dos pestañas).
2. Placa **NodeMCU 1.0 (ESP-12E Module)**, igual que en las pruebas.
3. Arriba del archivo, en **CALIBRACIÓN**, copia los valores que anotaste en las pruebas:
   - `PULSO_MIN` y `PULSO_MAX` de cada servo.
   - `PINZA_ABIERTA` y `PINZA_CERRADA`: ángulos del servo de la pinza (los `LIM_MIN`/`LIM_MAX` que encontraste ya armada).
   - `PASOS_VUELTA` del stepper (4096 o 4076).
4. Súbelo con la fuente apagada y VIN desconectado, como en las pruebas.

## 2. Primer encendido

1. Pon el brazo **a mano en la pose de inicio** (la de las bocinas montadas con el servo en 90°). Al encender, los servos saltan a esa pose y la base toma como cero la posición en la que esté.
2. Enciende la fuente y luego conecta el USB.
3. Abre `Web/interfaz_robot.html` en **Chrome o Edge** y pulsa **Conectar por USB**. Elige el puerto del NodeMCU. Cierra antes el Monitor Serie de Arduino, porque los dos no pueden usar el puerto a la vez.
4. Baja la velocidad al 30 % y mueve cada articulación de a poco con su barra.

### Revisar el sentido de giro

La vista de la interfaz es la referencia. Mueve cada barra hacia + y compara:

- **J2 +**: el brazo se inclina hacia atrás.
- **J3 +**: el antebrazo sube.
- **J4 +**: la punta de la pinza se levanta hacia adelante.
- **J1 +**: la base gira en sentido antihorario visto desde arriba.

Si alguna gira al revés, cambia su `invertir` a `true` (para J1, `J1_INVERTIR`) y vuelve a subir el programa. Si en 0 una pieza no queda bien alineada, corrígela con `ajuste` (en grados, por ejemplo `3.0` o `-2.5`).

## 3. Usar la interfaz

- **Barras**: mueven cada articulación. La línea sólida es el robot y la punteada es a dónde va.
- **Voltear vista lateral**: la vista lateral muestra el robot visto desde el lado del brazo que apunta a la izquierda. Si la miras desde el otro lado, pulsa este botón. La elección se recuerda en el navegador.
- **PARAR** (o la tecla `Esc`): se detiene donde está.
- **Soltar motores**: quita la fuerza a todos. El brazo cae, así que sostenlo antes.
- **Ir a un punto**: escribe X, Y y Z en mm de la **punta de la pinza** y su inclinación (−90° es hacia abajo). La interfaz calcula J1 a J4 con la tabla DH (está en el [póster](Docs/poster_A0.pdf)) y mueve todo a la vez. Si el punto no se alcanza, o alguna articulación tendría que pasar de ±90°, avisa y no mueve nada. También puedes hacer clic en la vista lateral. Una cruz roja en la vista superior marca el punto pedido.
  - Origen: centro de la base, a nivel de la mesa. X hacia adelante (donde apunta el brazo en la pose de inicio), Z hacia arriba.
  - La pinza va corrida 90 mm hacia un costado del brazo (el `d4 = −90` de la tabla). Por eso, en la pose de inicio, la punta está en (130, 90, 128) y no en Y = 0. Tampoco se llega a puntos a menos de 90 mm del eje de la base.
- **Secuencia**: lleva el brazo a una posición, pulsa **Guardar pose** y repite. Luego **Reproducir** las recorre en orden; cada movimiento hace que todas las articulaciones lleguen a la vez. La pausa (ms) de cada pose sirve para que la pinza termine de cerrar. Con **Exportar** guardas la secuencia en un archivo para otra PC.
- **Consola**: manda órdenes a mano (escribe `A` para la ayuda).
- Sin el robot conectado funciona en **modo simulación**, para practicar o preparar secuencias.

## 4. Por WiFi (sin cable)

El NodeMCU crea su propia red WiFi. No hace falta router ni internet.

1. Alimenta el NodeMCU por VIN (sin USB), como dice el [instructivo de armado](Docs/Instructivo_armado_manipulador_4GDL.pdf) (sección 7).
2. En la PC, conéctate a la red **Robot4GDL** con la clave **robot1234**.
3. Abre **http://192.168.4.1** en cualquier navegador. Es la misma interfaz y se conecta sola.

Mientras estés en esa red, la PC no tiene internet. Puedes cambiar el nombre y la clave en `WIFI_NOMBRE` y `WIFI_CLAVE`. Si solo vas a usar el USB, pon `USAR_WIFI 0`.

## 5. Control PID del hombro (J2)

### Qué hace

El servo trae por dentro su propio control, pero no sabe cuánto pesa el brazo. Con el brazo estirado cede unos grados y se queda ahí. Un potenciómetro en el eje del hombro mide el ángulo **real**, y el NodeMCU corrige la orden del servo 50 veces por segundo:

```
error      e = referencia − medida
corrección u = Kp·e + Ki·∫e dt + Kd·(−d medida/dt)     (máximo ±15°)
al servo     = referencia + u
```

- **P** (Kp) corrige en proporción al error de ahora.
- **I** (Ki) suma el error a lo largo del tiempo, así que lo lleva a cero aunque el peso siga tirando. Es la parte que elimina el "cedido".
- **D** (Kd) frena si la medida cambia muy rápido, y con eso reduce el sobreimpulso. Se calcula sobre la medida y no sobre el error, para que un escalón en la referencia no dé un golpe.
- **Anti-windup**: si la corrección llega a ±15°, la integral deja de crecer. Así no se "carga" cuando el brazo está trabado.

Es un control en **cascada**: el PID del NodeMCU es el lazo externo (posición medida) y el control interno del servo es el lazo interno.

### Conexión (sin soldar)

| Potenciómetro (10 kΩ lineal) | NodeMCU |
|---|---|
| extremo 1 | 3V3 (**nunca** 5 V) |
| extremo 2 | G |
| centro (cursor) | A0 |

Opcional: un condensador de 100 nF entre A0 y G, para menos ruido.

Va por fuera del Brazo, con el eje frente al tornillo central del horn del hombro. Ver [`Docs/img/pot_detalle.png`](Docs/img/pot_detalle.png).

- **Soporte:** imprime `STL/potenciometro/Soporte_potenciometro_J2.stl` (PLA, 3 perímetros, 30 % de relleno, con el pie sobre la cama y sin soportes). El pie se pega sobre el disco de la torreta, con la columna en el borde del disco y centrada frente al hombro. Tiene 2 agujeros M3 por si prefieres atornillarlo.
- **Potenciómetro:** la rosca pasa por el agujero alargado de la columna, el cuerpo queda afuera y la tuerca adentro. El agujero es alargado para subir o bajar ±2 mm hasta que el eje quede justo a la altura del tornillo del horn. Si el potenciómetro tiene una pestañita al lado de la rosca, dóblala o córtala con un alicate.
- **Unión:** un trozo de manguerita de 2–3 cm une el eje del potenciómetro con el tornillo central del horn. Pégala con silicona caliente sobre el tornillo.
- **Pose al montar:** brazo en la pose de inicio y perilla a la mitad de su giro.
- **Zona prohibida:** con el soporte puesto, el antebrazo y la mano no pueden bajar junto al hombro. El firmware (con `PID_SENSOR` en 1 o 2) y la interfaz (casilla "Tengo montado el soporte") rechazan esas poses y avisan.

En el firmware ya está `PID_SENSOR 1` (potenciómetro de J2 en A0). Si después agregan el de J3 con el multiplexor del laboratorio de dinámica, cambien a `2`.

### Calibrar (una vez)

1. Con el PID apagado, manda `J2 -40`. Comprueba con un transportador que el brazo esté realmente en −40° y corrígelo con `J2` si cede. Luego manda `L` y anota el número.
2. Haz lo mismo en `J2 40`.
3. Pon esos dos números en `CAL_ADC_M40[0]` y `CAL_ADC_P40[0]` y vuelve a subir el firmware.
4. Comprueba: en la consola, la columna de la medida (o la gráfica de la interfaz) debe coincidir con el transportador.

### Probar y ajustar desde la interfaz

En la tarjeta **Control PID del hombro (J2)**:

1. Estira el brazo (por ejemplo con "Ir a un punto" a X 220, Y 90, Z 120) para que el peso se note.
2. Con el PID **apagado**, pulsa **Prueba de escalón**: J2 salta 20° y vuelve. La tabla muestra el tiempo de subida, el sobreimpulso, el tiempo de establecimiento y el **error final**, que es lo que cede el servo.
3. Activa el PID y repite la prueba. El error final debería quedar cerca de 0.
4. Para ajustar: empieza con Ki = 0 y Kd = 0 y sube Kp hasta que oscile, luego déjalo en la mitad. Sube Ki hasta que el error final se corrija en menos de 1 s. Si hay mucho sobreimpulso, agrega un poco de Kd (0.01–0.05).
5. **CSV de la última prueba** descarga los datos (tiempo, referencia, medida, corrección) para graficarlos en el informe.

La gráfica en vivo necesita el USB, porque por WiFi llegan pocos datos por segundo. Sin el robot conectado, la tarjeta usa un **modelo simulado** del hombro que cede por su peso. Sirve para practicar, pero no lo presenten como medición.

### Órdenes nuevas

| Orden | Qué hace |
|---|---|
| `C 1` / `C 0` | activa / apaga el PID |
| `K 0.5 2 0.02` | ganancias Kp, Ki, Kd |
| `L` | lee el ADC del sensor (para calibrar) |
| `Q 20` | escalón: J2 salta de golpe a 20° |
| `T 50` | manda el estado cada 50 ms (`T 0` lo apaga) |

La línea de estado ahora termina en `pid medJ2 medJ3 corrJ2 corrJ3 ms`.

## Órdenes del programa (Monitor Serie a 115200, "Nueva línea")

| Orden | Qué hace |
|---|---|
| `J2 30` | J2 a +30° (vale para J1 a J4; los ángulos se cuentan desde la pose de inicio) |
| `P 80` | pinza al 80 % (0 abierta, 100 cerrada) |
| `M 0 20 -30 10 50` | J1 J2 J3 J4 y pinza a la vez, todas llegan juntas |
| `X 200 60 40 -90` | lleva la punta de la pinza al punto (200, 60, 40) mm, con la pinza hacia abajo; la inclinación es opcional |
| `V 50` | velocidad al 50 % |
| `H` | vuelve a la pose de inicio |
| `S` | parar |
| `R` | soltar todos los motores |
| `Z` | la posición actual de la base pasa a ser su cero |
| `?` | estado: `E j1 j2 j3 j4 pinza moviendo velocidad suelto` |

Se pueden juntar varias órdenes en una línea con `;`, por ejemplo `J1 20;P 100`.

## Si algo falla

- **El NodeMCU se reinicia al mover varios motores**: es la fuente (revisa el condensador y la tierra común) o baja la velocidad.
- **La base pierde la posición**: el stepper no tiene sensor de inicio. Llévala a mano a la pose de inicio y manda `Z`. Si pierde pasos al girar rápido, baja `J1_VEL` o sube `J1_US_PASO_MIN`.
- **Al conectar por USB el brazo salta a la pose de inicio**: es normal, porque el NodeMCU se reinicia al abrir el puerto.
- **"Este navegador no tiene Web Serial"**: usa Chrome o Edge, o el modo WiFi.
