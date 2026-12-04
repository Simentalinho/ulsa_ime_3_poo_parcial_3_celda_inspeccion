## Preguntas guía: delegación

### ¿Qué parte cambia de un dispositivo a otro y qué parte se repite?

Lo que cambia entre dispositivos es la regla utilizada para aceptar o rechazar una pieza. Cada dispositivo evalúa atributos distintos y utiliza criterios diferentes para determinar si una pieza cumple con los estándares de calidad.

Lo que se repite es el proceso general de inspección: obtener información de la pieza, consultar una regla de decisión y reportar si la pieza fue aceptada o rechazada. Todos los dispositivos siguen esa misma secuencia de trabajo, aunque sus criterios sean distintos
---

### ¿Esa parte podría ser responsabilidad de otro objeto? ¿Qué le preguntaría el dispositivo a ese objeto?

Sí. La lógica de aceptación puede delegarse a un objeto colaborador especializado en tomar decisiones.

De esta forma el dispositivo ya no contiene directamente la regla de aceptación, sino que le pregunta al colaborador si la pieza cumple o no con los requisitos establecidos
---

### ¿Les sirve poder cambiar al colaborador mientras el programa corre? Si es así, ¿cómo evitan que alguien les pase un colaborador nulo?

Sí. Poder cambiar el colaborador durante la ejecución permite modificar los criterios de evaluación sin crear nuevas clases o recompilar el proyecto.

Para evitar colaboradores nulos, el dispositivo debe recibir siempre una referencia válida o verificar que el puntero recibido no sea nulo antes de utilizarlo. También puede inicializarse con una regla predeterminada desde el constructor para garantizar que siempre exista un colaborador válido
---

### Cuando se clona un dispositivo que tiene un colaborador, ¿el clon comparte al colaborador o tiene su propia copia? ¿Qué problema aparece en cada caso?

La mejor opción es que el clon tenga su propia copia del colaborador.

Si varios dispositivos comparten el mismo colaborador, un cambio realizado por uno de ellos podría afectar inesperadamente a todos los demás dispositivos que utilicen ese mismo objeto.

En cambio, si cada clon posee una copia independiente, puede modificarse de forma individual sin afectar al prototipo ni a otros clones. Esta solución evita efectos secundarios y mantiene independencia entre los dispositivos
---

### ¿Qué tendrían que hacer para lograr lo mismo solo con herencia? ¿Cuántas clases saldrían? Esta respuesta es su análisis de ventajas y desventajas.

Si se quisiera lograr el mismo comportamiento únicamente mediante herencia, sería necesario crear una nueva clase para cada variante de regla de inspección.

Por ejemplo:

BasculaRangoNormal
BasculaRangoEstricto
BasculaRangoAmplio
SensorTemperaturaNormal
SensorTemperaturaEstricto
SensorTemperaturaAmplio

y así sucesivamente para cada combinación posible.

La principal desventaja es el incremento de clases y la dificultad para mantener el sistema. Cada nueva regla requeriría crear más clases derivadas.

La principal ventaja de la delegación es que separa la lógica de decisión del dispositivo. De esta manera las reglas pueden cambiarse durante la ejecución y pueden reutilizarse en distintos dispositivos sin crear nuevas jerarquías de herencia. Esto genera un diseño más flexible, reutilizable y fácil de mantener