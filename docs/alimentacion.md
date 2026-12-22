# Alimentación

El robot admite una batería **LiPo 3S o 4S**, sin cambiar nada en el firmware. Los motores siempre reciben 10,5 V del
regulador LTC, así que el robot se comporta igual con las dos. El montaje va **sin fusible**.

El esquema eléctrico completo está en [hardware.md](hardware.md). Lo que aparece allí a trazos no se ha comprobado en el
robot (ver [Por confirmar](#por-confirmar)).

## Baterías

| | 3S | 4S |
| --- | --- | --- |
| Llena (4,2 V por celda) | 12,6 V | 16,8 V |
| Aviso (3,5 V por celda) | 10,5 V | 14,0 V |
| Corte de motores (3,3 V por celda) | 9,9 V | 13,2 V |
| Trabajo del regulador para dar 10,5 V | Baja la tensión y, con la batería casi vacía, la sube | Siempre la baja |
| Probada en el robot | No (solo con una fuente de 12 V) | Sí, 21 dic. 2026: 16,48 V, motores con las ruedas en el aire |

- **Con 3S el regulador tiene que ser reductor-elevador (buck-boost).** Entre 10,5 y 9,9 V la batería está por debajo
  de la salida. Un regulador solo reductor deja de dar 10,5 V antes, porque además necesita algo de margen. El
  firmware no lo notaría: calcula el PWM suponiendo 10,5 V fijos (`MOTOR_SUPPLY_REGULATED 1`).
- **Con 4S nada puede ir directo a la batería** salvo el INA226 y los dos convertidores: 16,8 V supera los 13,5 V
  máximos del Motor Shield y los 16 V máximos de Vin del Due.
- Una 2S ya no está prevista. El firmware la sigue detectando, pero el regulador tendría que elevar siempre y la corriente de
  entrada sería mucho mayor.

## Recorrido de la corriente

1. **Batería → INA226.** El vatímetro va el primero, así que mide el consumo de todo el robot.
2. **INA226 → regulador LTC (10,5 V) → Motor Shield V2.** Alimenta los motores.
3. **INA226 → convertidor de 5 V → Raspberry Pi 4.** Va antes del LTC para que los picos de los motores no reinicien la
   Raspberry. Debe admitir al menos de 9 a 17 V de entrada y dar 3 A o más.
4. **Motor Shield → Vin del Due (10,5 V)**, con el jumper VIN del Motor Shield. Está por confirmar. Con esta conexión, el Due
   sigue encendido y puede parar los motores aunque se suelte el USB.
5. **Todas las masas (GND) van unidas.**

Consumo de los motores, estimado para un regulador con un 90 % de rendimiento:

| Situación | A 10,5 V | Batería 3S a 9,9 V | Batería 4S a 13,2 V |
| --- | --- | --- | --- |
| Límite continuo del driver (4 × 1,2 A) | 50 W | 5,7 A | 4,2 A |
| Pico del driver (4 × 3 A, 20 ms) | 126 W | 14 A | 11 A |

A eso hay que sumarle la Raspberry. El INA226 con shunt de 10 mΩ mide hasta 8,19 A: los picos
por encima se leen recortados, pero la tensión, que es la que decide el corte, se sigue midiendo bien.

## Sin fusible

Es una decisión de diseño. Nada corta la corriente si hay un cortocircuito entre la batería y los convertidores, y una
LiPo puede dar cientos de amperios, suficientes para quemar los cables o incendiar la batería. El corte del firmware no protege de esto, porque solo
suelta los motores. Por eso:

- Dejar el conector de la batería accesible, para poder desconectarla en un segundo.
- Aislar bien los cables de batería y comprobar la polaridad antes de enchufar.
- No dejar la batería conectada sin vigilancia.

## Corte por descarga

El firmware (`battery_monitor.h` y `config.h`):

1. Detecta el número de celdas al arrancar por la tensión en reposo: hasta 8,7 V es 2S, hasta 13,05 V es 3S y hasta
   17,4 V es 4S.
2. Avisa por debajo de 3,5 V por celda. El aviso sale en el registro de ros2serial, y la tensión, en `battery_state`.
3. Por debajo de 3,3 V por celda durante 2 s, suelta los motores hasta que se reinicia el Due.

Dos límites que conviene conocer:

- **Una 4S muy descargada se confunde con una 3S.** Si el Due arranca con una 4S a 13,05 V o menos (3,26 V por celda),
  la toma por una 3S casi llena y no cortaría hasta 9,9 V, que son 2,5 V por celda y dañan la batería. Hay que cargar la
  4S cuando salta el corte, y no reiniciar el Due para seguir. Tras cada arranque se puede comprobar el número de celdas con
  `ros2 topic echo --once /battery_state`: `cell_voltage` tiene un valor por celda.
- **El corte solo para los motores.** El pin EN del regulador no está cableado (`POWER_ENABLE_PIN = -1`), así que la
  Raspberry y los convertidores siguen gastando. Después de un corte hay que desconectar la batería.

## Por confirmar

| Qué | Por qué importa |
| --- | --- |
| Modelo exacto del regulador LTC, su corriente máxima y que sea buck-boost | Decide si mantiene los 10,5 V con una 3S por debajo de unos 11,5 V |
| Modelo del convertidor de 5 V y que esté conectado antes del LTC | Tiene que admitir los 16,8 V de una 4S llena |
| Si el Due recibe 10,5 V por Vin (jumper VIN del Motor Shield) o solo se alimenta por USB | Si solo va por USB, al soltar el cable el Due se apaga y no puede parar los motores |
| Tensión de alimentación de los encoders | Van directos al Due, que no tolera más de 3,3 V en sus pines |
| Condensador (unos 1000 µF) y TVS en la línea de 10,5 V | Recomendados: al frenar, los motores devuelven energía que el regulador no absorbe |
