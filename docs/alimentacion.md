# Alimentación

## Resumen

| Batería LiPo | Rango | Sin convertidor | Con buck-boost a 12 V |
| --- | --- | --- | --- |
| 2S | 6,0–8,4 V | Funciona, ~60 % de la velocidad máxima | Funciona a plena velocidad; corriente de entrada alta |
| 3S | 9,0–12,6 V | Funciona; encaje natural con motores de 12 V | Funciona |
| 4S | 12,0–16,8 V | **No**: supera 13,5 V del Motor Shield y 16 V del Due | Funciona |

## Opción recomendada: buck-boost regulado a 12 V

```text
Batería 2S–4S ── fusible ── interruptor ── INA (lado batería) ──┬── buck-boost 12 V ──┬── Motor Shield V2 (VIN motores)
                                                                │                     ├── condensador 1000 µF + TVS 15 V
                                                                │                     └── Due Vin (o buck 5 V aparte)
                                                                └── (EN del convertidor ← pin digital del Due)
```

- **Potencia:** los 4 motores pueden pedir ~8 A a 12 V (≈ 100 W) con picos mayores. Elegir un convertidor de
  ≥ 150 W con entrada al menos 6–20 V. Con 2S casi descargada (6,6 V) la corriente de entrada ronda 17 A:
  cables, conector y fusible deben estar dimensionados para ello.
- **Frenado regenerativo:** al frenar, los motores devuelven energía al bus de 12 V y el convertidor no la
  absorbe. Poner un condensador electrolítico grande y un TVS de ~15 V en el bus.
- **Vatímetro en el lado de la batería:** mide la tensión real para el corte por descarga y la energía consumida.
  El INA219 (±8 A) se queda corto con 2S en picos; para 2S usar un INA226 con shunt de 2–5 mΩ, o poner un
  segundo INA219 en el bus de 12 V para la compensación de PWM.

## Corte por descarga

El firmware:

1. Detecta el número de celdas al arrancar por la tensión en reposo (≤ 8,6 V → 2S, ≤ 12,9 V → 3S, ≤ 17,2 V → 4S).
2. Avisa por `/battery_state` a 3,5 V por celda.
3. A 3,3 V por celda (filtrado durante 2 s para no saltar en picos de corriente) suelta los motores y, si está
   cableado, apaga el convertidor por su pin EN.

Sin convertidor, el firmware usa la tensión medida para escalar el PWM: `pwm = u / Vbat · 4095`.
