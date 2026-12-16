# Modelo e identificación del motor

El trabajo de modelado se hizo en tres fases; cada carpeta conserva su README original con el detalle.

1. **Primera identificación, 2021** ([modelado/motor/v1_simscape](../modelado/motor/v1_simscape)): función de
   transferencia de primer orden con y sin rueda, a 6 V y 12 V, y modelo Simscape.
2. **Modelo físico, 2021–2023** ([modelado/motor/teoria](../modelado/motor/teoria)): modelo en espacio de estados
   x = [ω, i] con reductora, parámetros obtenidos del datasheet y referencias bibliográficas.
3. **Identificación en espacio de estados, 2023** ([modelado/motor/identificacion](../modelado/motor/identificacion)):
   ensayos chirp y escalones en los 4 motores con INA219; estructura A = [-M1 M2; -M3 -M4], B = [0; M5].

## Datos del datasheet a 12 V

| Punto | Par (N·m) | Velocidad (rad/s) | Corriente (A) |
| --- | --- | --- | --- |
| Vacío | 0 | 15,7 | 0,11 |
| Bloqueo | 2,65 | 0 | 5,2 |
| Máxima eficiencia | 0,31 | 13,6 | 0,68 |
| Máxima potencia | 1,37 | 7,65 | 2,6 |

## Controlador en el firmware

El controlador de velocidad discreto (T = 25 ms) usado en el firmware tiene dos bloques de primer orden por
motor, con polo en 0,9512, y su salida en voltios. Al estar en voltios, el modelo es válido para cualquier
tensión de alimentación siempre que el PWM se escale con la tensión real de la batería.

## Reidentificación (dic. 2026)

Con los CSV de `modelado/motor/identificacion`, teniendo en cuenta que el INA219 mide la corriente del lado de
la fuente (i_bat = duty · i_motor), y fijando R = 2,3 Ω y Kt = 0,51 N·m/A de la hoja de datos, los 4 motores dan
valores coherentes (referidos al eje de salida, con rueda):

| Parámetro | Valor |
| --- | --- |
| Ke | ≈ 0,69 V·s/rad |
| J | ≈ 0,0082 kg·m² |
| Fricción de Coulomb | ≈ 0,11 N·m |
| Fricción viscosa | ≈ 0 |
| L | ≈ 5 mH (poco identificable a 40 Hz) |

Los valores antiguos de `s_parametros.m` (Ke = 0,256, b = 0,108) predicen 3,4 A en vacío y no cuadran con la
corriente medida. Con Ke = 0,69, la velocidad en vacío a 12 V sale 12/0,69 ≈ 17,4 rad/s, cerca de los 15,7 rad/s
del datasheet. El detalle está en `modelado/matlab/`.
