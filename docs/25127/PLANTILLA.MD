# Documentación de la clase: SensorTemperatura

**Documentación elaborada por:** Humberto  
**Matrícula:** 25127  
**Integrante:** Humberto 

## 1. Propósito

**¿Qué representa tu clase y qué revisa o registra de cada pieza?**

La clase ReporteTurno representa el resumen de resultados generados durante un turno de inspección. Su función es almacenar la cantidad de piezas inspeccionadas, las piezas aceptadas y los rechazos detectados durante el proceso.

Además, lleva un registro de los dispositivos que provocaron rechazos, permitiendo identificar qué parte de la celda de inspección detectó cada incumplimiento de calidad.

**¿Quién usa tu clase y para qué?**

La clase es utilizada principalmente por CeldaInspeccion. Durante la inspección de las piezas, la celda registra los resultados en un objeto ReporteTurno, el cual acumula toda la información necesaria para generar el reporte final del turno

---

## 2. Decisiones de diseño

**¿De qué clase o clases hereda tu clase y por qué?**

ReporteTurno no hereda de ninguna otra clase del proyecto.

Se diseñó como una clase independiente porque su única responsabilidad es almacenar y organizar los resultados obtenidos durante las inspecciones realizadas por los dispositivos de la celda


**Atributos propios de tu clase y para qué sirve cada uno:**

int inspeccionadas: almacena la cantidad total de piezas inspeccionadas durante el turno.

int aceptadas: almacena la cantidad de piezas que fueron aceptadas.

std::map<std::string, int> rechazos_: almacena la cantidad de rechazos registrados por cada dispositivo. La clave corresponde al identificador del dispositivo y el valor representa cuántas veces rechazó una pieza.

**Métodos que sobrescribes con `override` y cómo implementaste la regla de inspección:**

- `

**¿Qué métodos de tu clase son `const` y por qué?**


inspeccionadas() const
aceptadas() const
rechazadas() const
operator==(...) const

Estos métodos únicamente consultan información almacenada en el reporte y no modifican el estado interno del objeto.

**Lo particular de tu clase. ¿Qué significa `final` y por qué tiene sentido en esta clase?**

A diferencia de los dispositivos de inspección, ReporteTurno no realiza evaluaciones sobre las piezas. Su responsabilidad consiste en recopilar y presentar los resultados generados por todos los dispositivos de la celda.

En la versión semestral del proyecto, esta clase conserva la misma responsabilidad que tenía en el tercer parcial. Sin embargo, debe seguir funcionando correctamente cuando los dispositivos son creados mediante el patrón Prototipo y utilizan Delegación para tomar decisiones de aceptación o rechazo

---

## 3. Pruebas

**¿Cómo comprobaste que tu clase funciona? ¿Qué piezas del turno te sirvieron para verificarla?**

Se verificó ejecutando la celda de inspección completa y comprobando que los resultados mostrados en el reporte coincidieran con las decisiones tomadas por los dispositivos durante la inspección.

También se compararon reportes generados a partir de diferentes ejecuciones utilizando el operador ==

Algunos casos representativos fueron:

Que cada pieza inspeccionada incrementara correctamente el contador de inspecciones.
Que las piezas aceptadas incrementaran correctamente el contador de aceptadas.
Que los rechazos se registraran en el dispositivo correspondiente.
Que el total de piezas rechazadas coincidiera con la diferencia entre inspeccionadas y aceptadas.
Que el reporte siguiera funcionando después de introducir Prototipos y Delegación en el proyecto.

---

## 4. Bitácora

**Dudas que tuviste y cómo las resolviste:**

Una de las principales dudas fue determinar si ReporteTurno requería modificaciones al implementar los patrones Prototipo y Delegación.

Después de analizar el diseño del proyecto, se concluyó que la responsabilidad del reporte seguía siendo la misma: registrar y mostrar resultados. Por ello, la mayor parte de la lógica permaneció sin cambios, verificando únicamente que siguiera funcionando con los nuevos dispositivos clonados.

**Errores que encontraste y cómo los corregiste:**

Durante la integración de Prototipos se realizaron pruebas para asegurar que los dispositivos clonados registraran correctamente sus resultados en el reporte.

También se verificó que la información de rechazos continuara asociándose correctamente a los identificadores de los dispositivos y que los resultados generados por la celda coincidieran con los esperados después de los cambios del semestral