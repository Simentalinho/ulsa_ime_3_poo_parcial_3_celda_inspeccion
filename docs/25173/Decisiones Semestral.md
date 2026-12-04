# Decisiones de Diseño – Proyecto Semestral (Unidad VI)

## 1. Preguntas guía: Patrón Prototipo

* **¿Por qué no usar el constructor de copia con `Dispositivo*`?**
  Ocurre *object slicing* (se copia solo la parte de `Dispositivo` y se pierden los atributos de las derivadas), además de que `Dispositivo` es abstracta y no se puede instanciar.

* **¿Qué regresa `clonar()` y quién es dueño de la copia?**
  Regresa `Dispositivo*` (puntero crudo) para permitir retorno covariante (`CalibradorLaser*`) en las derivadas. El catálogo crea el clon con `new` y `CeldaInspeccion` se vuelve dueña y lo libera con `delete` en su destructor.

* **¿El clon conserva el `id` o usa uno nuevo? ¿`clonar()` recibe parámetros?**
  Conserva el mismo `id` y `clonar()` no recibe parámetros, porque `main` arma la celda con un solo dispositivo de cada tipo y `ReporteTurno` valida esos IDs exactos (`"B-01"`, `"L-01"`, etc.). Si hubiera dos iguales en la misma celda, sus conteos en el reporte se mezclarían.

* **Si clonan una báscula o calibrador ya calibrado, ¿el clon sale calibrado?**
  Sí (`desfase_ = 0.0`), porque copia el estado actual del prototipo. Eso es justo lo que se busca: calibrar el modelo una sola vez y sacar réplicas listas para usar.

* **Con herencia múltiple, ¿dónde se declara `clonar()`?**
  Solo en `Dispositivo` (`virtual Dispositivo* clonar() const = 0;`). `Calibrable` solo define la capacidad de calibrar; declararlo en ambas causaría ambigüedad.

* **¿Quién es dueño de los prototipos y qué pasa con una clave inexistente?**
  `main` es dueño de los prototipos (viven en el *stack*) y el catálogo solo guarda sus direcciones para clonarlos. Si se pide una clave inexistente, regresa `nullptr` (o lanza excepción) sin tronar el programa.

* **¿Quién es dueño de los clones? ¿Agregación o composición?**
  Pasa a **composición**: `CeldaInspeccion` es dueña de los clones desde que se agregan hasta que termina el programa y su destructor los borra, evitando memoria sin liberar o punteros colgantes.

* **Si llega un dispositivo nuevo, ¿se modifica el catálogo?**
  No. Como el catálogo trabaja solo con punteros a `Dispositivo`, basta con registrar el nuevo prototipo en `main` sin tocar el código del catálogo.

## 2. Preguntas guía: Delegación

* **¿Qué parte cambia y qué parte se repite en las inspecciones?**
  Se repite el flujo: leer el atributo de la pieza (aplicando el `desfase_` si es calibrable) y devolver un `bool`. Cambia la regla de aceptación (los rangos o criterios específicos de longitud, peso, temperatura, visión o dureza).

* **¿Esa parte puede ser de otro objeto y qué le preguntaría el dispositivo?**
  Sí, de un objeto colaborador de regla/criterio (`ReglaLongitud`, `ReglaTemperatura`, etc.). El dispositivo mide la magnitud y le pregunta `regla_->evaluar(valorMedido)` para saber si pasa o no.

* **¿Sirve cambiar al colaborador en ejecución y cómo evitan nulos?**
  Sí, sirve para cambiar tolerancias sin crear otro dispositivo. En `setRegla(...)` se valida `if (nuevaRegla == nullptr) return;` (y el constructor pone una regla por defecto si recibe `nullptr`) para nunca quedarse sin colaborador.

* **Al clonar un dispositivo, ¿comparte el colaborador o tiene su propia copia? ¿Qué problema hay en cada caso?**
  Tiene **su propia copia** (copia profunda con `regla_->clonar()`). Si lo compartieran (copia superficial), cambiar la regla en un clon afectaría al prototipo y los destructores harían doble `delete` sobre el mismo puntero; con copia profunda cada clon es independiente, aunque requiere implementar constructor de copia, asignación y destructor.

* **¿Qué pasaría solo con herencia y cuántas clases saldrían? (Ventajas y desventajas)**
  Habría que crear una subclase por cada combinación de máquina y regla (ej. 5 máquinas × 3 reglas = 15 clases en lugar de 5). Con delegación evitamos esa explosión de clases y podemos cambiar reglas en ejecución, a cambio de manejar un poco más de memoria y punteros entre objetos.