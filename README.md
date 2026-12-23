# Panel de Control de Invernaderos (IHM)


Interfaz Hombre-Máquina desarrollada para la supervisión y el control de 3 invernaderos con 6 sectores de riego cada uno, gestión de alarmas en tiempo real y simulador integrado para pruebas.


### 1. Inicio de sesión y roles

Al abrir la aplicación aparece la pantalla de acceso por PIN. Se puede introducir pulsando los botones en pantalla o con el teclado numérico del ordenador.

Dentro de la aplicación hay diferentes roles que tendrán permisos acordes a su posición.

Agricultor -> Contraseña: `1234` -> Consulta de datos, históricos y registro de alarmas. Acceso restringido a \*Acciones\*, \*Configuración\* y \*Esquema hidráulico\* (muestra aviso de permiso). |

Administrador -> Contraseña: `2222` -> Acceso completo a todas las pantallas y acciones.

Mantenimiento -> Contraseña: `9999` -> Acceso completo a todas las pantallas y acciones. 



**--> Nota: en la pantalla de PIN también hay un botón `Simulador` para abrir la ventana de pruebas si no está visible.**


### 2. Cómo moverse por la interfaz

Menú desplegable (`☰`): abre el menú lateral con las secciones principales:

- Datos:

- Históricos

- Acciones (aparece con candado `🔒` si el usuario es Agricultor)

- Alarmas (muestra entre paréntesis el número de alarmas activas)

- Cerrar sesión (parte inferior del menú, junto al indicador del rol actual)

- Selector de invernadero: botones en la parte central para cambiar entre `Vista general`, `Inv. 1`, `Inv. 2` `Inv. 3` (en Acciones, Configuración y Esquema solo se muestran `Inv. 1–3`).

- Reloj y acceso al simulador: en la derecha de la cabecera.

- Banner de alarma activa: cuando hay al menos una alarma activa, aparece un banner con el color de su prioridad (rojo crítica, naranja alta, amarillo media). Al pulsarlo (Ver) lleva directamente a la pantalla de resolución de esa alarma.


### 3. Dónde está cada pantalla y para qué sirve

- Datos 

Vista general: tarjetas resumen de los 3 invernaderos + tarjeta de condiciones Exterior (temperatura, humedad relativa y radiación solar).

Por invernadero: detalle del estado y valores de un invernadero concreto. Si una fila tiene una alarma asociada, es clicable y abre directamente el detalle de la alarma.

- Históricos

Selector de rango temporal arriba: 24 h, 7 días o 30 días.

Vista general: 4 gráficas comparativas de los 3 invernaderos (temperatura interior, humedad interior, humedad del suelo media y radiación).

Por invernadero: gráfica de temperatura interior + cuadrícula 3x2 con la humedad del suelo de los 6 sectores (`S1–S6`), mostrando líneas discontinuas de umbral máximo y mínimo.

- Acciones

**Tarjeta Cambiar modo**: botones Todo a automático, Todo a manual y acceso a Config. (umbral y franjas de riego).

**Tarjetas de actuadores**: Ventanas cenitales, Malla de sombreo, Calefacción y Riego sectores 1–6.

El selector de consigna (apertura %, extensión %, temperatura °C o duración min) está siempre visible; en modo Automático se muestra deshabilitado en gris, y en Manual permite ajustar el valor y guardar/accionar previa confirmación.

**Tarjeta Estado bombas y válvulas**: resumen rápido de la bomba y las 6 válvulas (`V1–V6`) con el botón Abrir esquema.


**Esquema hidráulico**: Diagrama interactivo con la bomba principal y las 6 válvulas de sector (`V1–V6`).

Al pulsar la bomba o cualquier válvula se abre su panel lateral derecho para cambiar entre modo Auto/Manual, ajustar potencia/apertura y abrir, cerrar o rearmar (siempre con diálogo de confirmación).


**Configuración**: Permite modificar los umbrales de activación automática de ventanas, malla de sombreo, calefacción y riego del invernadero seleccionado.**

Gestión de franjas horarias de riego: añadir nuevas franjas (hora, minuto y duración) mediante ventana emergente o eliminarlas.


- Registro de alarmas

Lista de alarmas y eventos filtrable por Vista general o por invernadero. Pulsando una alarma activa se abre su detalle.ç

- Alarma activa

Muestra dónde ocurre, causa, consecuencia y pasos numerados (Qué hacer).

Permite Reconocer (silenciar) la alarma (sigue activa hasta resolverse) o Ejecutar acción (pasa por la pantalla de confirmación).


