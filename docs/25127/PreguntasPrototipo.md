## ¿Por qué no pueden copiar un dispositivo usando el constructor de copia a través de un Dispositivo*?

Porque al copiar un objeto mediante un puntero o referencia a Dispositivo se pierde la información específica de la clase derivada. Este problema se conoce como object slicing. Como consecuencia, la copia conservaría únicamente la parte correspondiente a Dispositivo y no las características propias de cada dispositivo concreto
---

## ¿Qué debe regresar clonar()? ¿Quién es el dueño de la copia y quién la libera? ¿Puntero crudo o std::unique_ptr?

clonar() debe regresar un std::unique_ptr<Dispositivo> que apunte a una nueva copia del objeto.

La propiedad del clon se transfiere al objeto que lo recibe, normalmente el catálogo o la celda de inspección. Al utilizar std::unique_ptr, la liberación de memoria ocurre automáticamente cuando el objeto deja de existir, evitando fugas de memoria y punteros colgantes
---

## ¿Un clon debe tener la misma identidad (id) que su prototipo, o una nueva?

El clon debe tener una nueva identidad.

Si varios dispositivos compartieran el mismo identificador, el reporte podría confundir los resultados y los rechazos registrados por cada dispositivo. Al asignar un identificador diferente a cada clon se garantiza que cada dispositivo pueda identificarse correctamente dentro de la celda de inspección
---

## Si clonan una báscula ya calibrada, ¿el clon sale calibrado? ¿Eso es lo que quieren?

Sí. Si la calibración forma parte del estado interno de la báscula, el clon debe conservar esa información.

Esto es precisamente uno de los objetivos del patrón Prototipo: poder generar copias listas para utilizarse sin tener que configurarlas nuevamente. De esta manera una báscula previamente calibrada puede clonarse conservando su configuración y comportamiento
---

## Con herencia múltiple: ¿clonar() se declara en Dispositivo, en Calibrable o en ambas? ¿Qué tipo regresa?

clonar() se declara en Dispositivo, ya que todos los dispositivos del sistema deben poder clonarse independientemente de si son calibrables o no.

El método regresa un std::unique_ptr<Dispositivo>, permitiendo utilizar polimorfismo y trabajar con cualquier dispositivo mediante la interfaz común de la clase base.

La interfaz Calibrable mantiene únicamente las operaciones relacionadas con la calibración
---

## ¿Quién es el dueño de los prototipos del catálogo? ¿Qué debe pasar si se pide una clave que no existe?

El catálogo es el dueño de los prototipos que almacena.

Los prototipos permanecen registrados durante toda la ejecución del programa y sirven como modelos para generar nuevas copias.

Si se solicita una clave inexistente, el catálogo debe manejar la situación de forma segura, por ejemplo regresando nullptr o generando una excepción controlada, evitando que el programa falle inesperadamente
---

## ¿Quién es el dueño de los clones que entrega el catálogo? ¿Cuánto tiempo vive cada clon y cuánto tiempo los necesita la celda?

El dueño inicial del clon es quien recibe el std::unique_ptr generado por el catálogo.

Los clones viven mientras la celda de inspección los necesite para realizar las inspecciones del turno. Cuando dejan de utilizarse, los std::unique_ptr liberan automáticamente la memoria asociada.

De esta forma siempre existe un propietario responsable de cada clon y se evita el problema de los punteros colgantes mencionado en el documento
---

## Si mañana llega un dispositivo nuevo, ¿hay que modificar el catálogo?

No debería ser necesario modificar la lógica interna del catálogo.

Únicamente se registra un nuevo prototipo del nuevo dispositivo utilizando la misma interfaz que utilizan los demás. Gracias al polimorfismo y al patrón Prototipo, el catálogo puede trabajar con cualquier dispositivo que implemente correctamente clonar().

Esto permite extender el sistema sin alterar el código existente del catálogo