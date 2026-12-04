¿Qué parte cambia y qué parte se repite en las inspecciones?
Se repite el flujo: leer el atributo de la pieza (aplicando el desfase_ si es calibrable) y devolver un bool. Cambia la regla de aceptación (los rangos o criterios específicos de longitud, peso, temperatura, visión o dureza).

¿Esa parte puede ser de otro objeto y qué le preguntaría el dispositivo?
Sí, de un objeto colaborador de regla/criterio (ReglaLongitud, ReglaTemperatura, etc.). El dispositivo mide la magnitud y le pregunta regla_->evaluar(valorMedido) para saber si pasa o no.

¿Sirve cambiar al colaborador en ejecución y cómo evitan nulos?
Sí, sirve para cambiar tolerancias sin crear otro dispositivo. En setRegla(...) se valida if (nuevaRegla == nullptr) return; (y el constructor pone una regla por defecto si recibe nullptr) para nunca quedarse sin colaborador.

Al clonar un dispositivo, ¿comparte el colaborador o tiene su propia copia? ¿Qué problema hay en cada caso?
Tiene su propia copia (copia profunda con regla_->clonar()). Si lo compartieran (copia superficial), cambiar la regla en un clon afectaría al prototipo y los destructores harían doble delete sobre el mismo puntero; con copia profunda cada clon es independiente, aunque requiere implementar constructor de copia, asignación y destructor.

¿Qué pasaría solo con herencia y cuántas clases saldrían? (Ventajas y desventajas)
Habría que crear una subclase por cada combinación de máquina y regla (ej. 5 máquinas $\times$ 3 reglas = 15 clases en lugar de 5). Con delegación evitamos esa explosión de clases y podemos cambiar reglas en ejecución, a cambio de manejar un poco más de memoria y punteros entre objetos.