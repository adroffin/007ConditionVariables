# 007ConditionVariables

# Lab 007 – Condition Variables (Zombie Bridge Crossing)

## Descripción del Laboratorio

Este laboratorio consiste en la implementación de un problema clásico de **sincronización de hilos**, donde múltiples estudiantes (threads) deben cruzar un puente bajo ciertas restricciones.

El escenario simula una situación donde:

* Existe un **puente unidireccional**
* Tiene una **capacidad máxima de 4 personas**
* Solo permite tráfico en **una dirección a la vez**

El objetivo es coordinar correctamente el acceso al puente utilizando **mutex y variables de condición**, evitando condiciones de carrera y garantizando un flujo seguro de ejecución.

---

## Objetivos

* Aplicar conceptos de sincronización con **pthread**
* Implementar control de acceso concurrente a un recurso compartido
* Evitar condiciones de carrera y *busy waiting*
* Utilizar correctamente:

  * `pthread_mutex_t`
  * `pthread_cond_t`

---

## Reglas del Problema

1. Máximo **4 estudiantes** en el puente al mismo tiempo
2. Solo se permite **una dirección a la vez**:

   * 0 → Derecha
   * 1 → Izquierda
3. Cada estudiante:

   * Espera entre **0 y 5 segundos** antes de intentar cruzar
   * Tarda entre **1 y 3 segundos** en cruzar
4. Si el puente está lleno o en dirección contraria → el thread debe **esperar**
5. Al salir del puente → debe **notificar a otros threads**

---

## Enfoque de Solución

Para resolver el problema se utilizó el siguiente enfoque:

### Variables globales

* `on_bridge`: cantidad de estudiantes en el puente
* `current_direction`: dirección actual del flujo
* `mutex`: para exclusión mutua
* `cond`: variable de condición para sincronización

---

### Control de acceso

Un estudiante puede cruzar solo si:

* El puente **no está lleno**
* La dirección coincide con la actual o el puente está vacío

---

### Entrada al puente

* Se incrementa el contador de estudiantes
* Se establece la dirección actual
* Se registra el tiempo de espera

---

### Salida del puente

* Se decrementa el contador
* Si el puente queda vacío → se libera la dirección
* Se despiertan los threads en espera con:

```c
pthread_cond_broadcast(&cond);
```

---

## Flujo de un Thread (Estudiante)

1. Espera un tiempo aleatorio (simula llegada)
2. Intenta acceder al puente
3. Cruza el puente
4. Sale del puente

---

## Métricas

Se implementó el cálculo de:

* **Tiempo de espera por estudiante**
* **Promedio de tiempo de espera**

Esto permite evaluar la eficiencia de la sincronización.

---

## Ejemplo de Salida

```
Inge 01 arrives wanting to go Left
Inge 01 crosses to the Left (on bridge: 1)
Inge 02 arrives wanting to go Right
Inge 01 exits bridge (on bridge: 0)
Inge 02 crosses to the Right (on bridge: 1)
```

---

## Compilación y Ejecución

### Compilar

```bash
make
```

### Ejecutar

```bash
make run
```

### Limpiar

```bash
make clean
```