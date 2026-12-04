# Documentación de la clase Bascula

**Documentación elaborada por:** Alejandro Serrato de la Rosa  
**Matrícula:** 25206  
**Clase asignada:** Bascula

## 1. Propósito

La báscula `B-01` se encarga de medir el peso de cada pieza durante el proceso de inspección. La celda utiliza este dispositivo para verificar que el peso de las piezas se encuentre dentro del rango permitido, de 10.0 a 15.0 kg, y determinar si cumplen con este criterio de calidad.

En esta versión del proyecto, la báscula incorpora el patrón de diseño Prototype y delega la evaluación del peso a un objeto colaborador, permitiendo separar la medición de los criterios de aceptación.

## 2. Decisiones de diseño

`Bascula` hereda de `Dispositivo` e implementa la interfaz `Calibrable`. El constructor recibe el identificador del dispositivo y un puntero a un objeto `ReglaPeso`, además de inicializar el atributo privado `desfase_` con un valor de +0.4 kg.

El método `inspeccionar()` obtiene el peso de la pieza mediante `pieza.peso()`, suma el desfase de medición y delega la evaluación del resultado al método `acepta()` del colaborador `ReglaPeso`.

La implementación `ReglaPesoNormal` establece el rango de aceptación de 10.0 a 15.0 kg. De esta manera, la báscula se encarga de obtener el peso medido, mientras que la regla determina si cumple con el criterio de calidad.

El método `calibrar()` establece el desfase en 0.0 para eliminar la diferencia de medición. Por otra parte, `descripcion()` devuelve el nombre del dispositivo: `Bascula`.

Los métodos `inspeccionar()` y `descripcion()` son constantes (`const`) porque no modifican el estado del dispositivo durante su ejecución.

### Implementación del patrón Prototype

La clase implementa el método `clonar()`, que genera una copia de la báscula mediante su constructor de copia.

Esto permite que el `CatalogoPrototipos` cree nuevas instancias sin necesitar conocer directamente los detalles de construcción de la clase `Bascula`.

Cada clon conserva su propio estado de medición, incluyendo el desfase, mientras comparte el colaborador `ReglaPeso` con el prototipo original.

### Implementación de delegación

La báscula delega la evaluación del peso al objeto `ReglaPeso`, evitando incorporar directamente los criterios de aceptación dentro de su método de inspección.

Esta separación permite modificar la regla de evaluación sin tener que modificar la implementación principal de la báscula.

La clase conserva un puntero no propietario al colaborador, por lo que este debe permanecer disponible durante el tiempo de vida de las básculas que lo utilizan.

## 3. Pruebas

En la versión anterior del proyecto se verificó el funcionamiento de la báscula durante la ejecución general de la celda de inspección.

Se comprobó que el dispositivo realizara correctamente su calibración y aplicara el rango de aceptación establecido. Durante el procesamiento de las 12 piezas del turno, la báscula registró 2 rechazos, correspondientes a las piezas que no cumplieron con el criterio de peso.

También se comprobó que el funcionamiento de la báscula no afectara los resultados de los demás dispositivos.

La ejecución de esa versión obtuvo 12 piezas inspeccionadas, 6 aceptadas y 6 rechazadas, mostrando el mensaje `Reporte correcto`.

Para la versión semestral se contempla verificar la clonación de la báscula y comprobar que la modificación del estado de un clon no altere el estado del prototipo original.

## 4. Bitácora

Se realizó una revisión de la declaración e implementación de la clase `Bascula`, verificando la herencia de `Dispositivo`, la implementación de `Calibrable`, el encapsulamiento del atributo `desfase_` y la correspondencia entre los archivos `Bascula.h` y `Bascula.cpp`.

Se revisaron las condiciones de medición, el desfase inicial de +0.4 kg y el procedimiento de calibración a cero.

Posteriormente, se incorporó el patrón Prototype mediante el método `clonar()`, permitiendo generar copias de la báscula a partir de una instancia existente.

También se implementó la delegación de la evaluación del peso mediante el colaborador `ReglaPeso`, separando la responsabilidad de medición de la lógica que determina la aceptación de una pieza.

Finalmente, se actualizó la documentación técnica de la clase para reflejar las modificaciones realizadas en el proyecto semestral.