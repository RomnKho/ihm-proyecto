# Versión para el panel táctil de la caseta de riego (1024 × 600)

El simulador de alarmas empieza cerrado: ábrelo con «Abrir simulador» en la cabecera.

# Proyecto Invernaderos — IHM (Qt 6.8+ / qmake / C++ + QML)

Versión completa y actualizada con todos los cambios de diseño:
1. **Cabecera centrada y más grande:** el título de cada pantalla aparece centrado arriba y los botones de selección de invernadero centrados justo debajo. El botón de menú (☰) queda alineado verticalmente en medio del título y los botones.
2. **Esquema hidráulico mejorado:**
   - Control **Auto / Manual** y **porcentaje de apertura objetivo (10–100 %)** en cada válvula (deshabilitado en Auto, habilitado en Manual), con pantalla de confirmación tanto al abrir como al cerrar.
   - Control **Auto / Manual** y **porcentaje de funcionamiento (10–100 %)** en la bomba principal (deshabilitado en Auto, habilitado en Manual), con confirmación al encender/parar o rearmar.
   - Etiqueta de sectores cambiada de `Suelo X %` a `Humedad suelo X %`.
3. **Filtro por invernadero en Registro de alarmas:** añadidos los botones `Vista general`, `Inv. 1`, `Inv. 2` e `Inv. 3` en la cabecera de Registro de alarmas para filtrar la lista.
4. **Alineación en Acciones:** los botones de la tarjeta `Cambiar modo` quedan alineados con los botones de las demás tarjetas de actuadores.
5. **6 sectores (S1–S6), menú desplegable (☰) y gráficos específicos en Históricos.**

## Requisitos y compilación
- Qt 6.8+ con módulos: `core`, `gui`, `qml`, `quick`, `quickcontrols2`, `widgets`, `charts`, `graphs`.
- Compilador C++17.
- Abrir `Invernaderos.pro` en Qt Creator y ejecutar (`Ctrl+R`).

## PINs de acceso
- `1234` → Agricultor
- `2222` → Administrador
- `9999` → Mantenimiento
