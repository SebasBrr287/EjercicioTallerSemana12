# Análisis de Requerimientos: Sistema de Gestión de Inventario y Clientes (SGIC)

[cite_start]Este documento define los **Requerimientos Funcionales (RF)** para el desarrollo del software modular en C destinado a la "Concesionaria Ruedas de Oro"[cite: 10, 13, 14]. [cite_start]Además, se detalla cómo el procedimiento de venta descrito en el caso de prueba se alinea y cumple con cada uno de estos requerimientos[cite: 16].

---

## 1. Requerimientos Funcionales del Software (RF)

[cite_start]Para solucionar los problemas de registro manual y optimizar la atención al cliente, el sistema debe cumplir obligatoriamente con las siguientes funciones[cite: 11, 13]:

* [cite_start]**RF-01: Gestión de Persistencia de Datos (Archivos):** El sistema debe almacenar y recuperar de forma permanente toda la información de los vehículos, clientes y transacciones utilizando archivos en C[cite: 5, 6, 20].
* [cite_start]**RF-02: Consulta de Disponibilidad de Inventario:** El sistema debe permitir verificar de manera inmediata si un vehículo específico se encuentra disponible en el inventario para la venta[cite: 12, 14, 15].
* [cite_start]**RF-03: Búsqueda Avanzada por Filtros (Preferencias y Presupuesto):** El módulo de búsqueda debe permitir filtrar los vehículos según las preferencias del cliente (marca, tipo de modelo) y su presupuesto económico disponible[cite: 12, 17].
* [cite_start]**RF-04: Registro de Transacciones de Venta:** El sistema debe permitir registrar cada venta realizada de manera formal dentro del sistema[cite: 17, 18].
* [cite_start]**RF-05: Diseño Modular:** El código fuente debe estar estructurado en módulos o funciones claras para garantizar la eficiencia en el manejo dinámico de los datos[cite: 14, 15].

---

## 2. Alineación del Procedimiento de Venta con los Requerimientos

[cite_start]A continuación, se desglosa el caso de prueba de la venta realizada a "Ruben" por el asesor "José" y cómo interactúa secuencialmente con los requerimientos del software[cite: 16, 17]:

| Etapa del Proceso de Venta | Descripción en el Caso de Prueba | Requerimiento Funcional Alineado |
| :--- | :--- | :--- |
| **1. Carga Inicial** | [cite_start]El sistema arranca leyendo el estado actual del inventario de la concesionaria desde los archivos de almacenamiento[cite: 5, 20]. | [cite_start]**RF-01** (Persistencia de Datos) [cite: 5, 20] |
| **2. Filtrado Inicial** | [cite_start]José busca e identifica dentro del sistema todos los modelos de camionetas de marca Chevrolet que se encuentran listadas como disponibles[cite: 17]. | [cite_start]**RF-02** y **RF-03** (Disponibilidad y Filtros) [cite: 12, 17] |
| **3. Restricción Presupuestaria** | [cite_start]Al notar que el cliente cuenta con un presupuesto máximo de $14.000,00, el asesor filtra la lista para mostrar solo las opciones que se ajusten a esta capacidad económica[cite: 17]. | [cite_start]**RF-03** (Búsqueda por Presupuesto) [cite: 12, 17] |
| **4. Selección y Cierre** | [cite_start]Ruben evalúa las opciones filtradas en el sistema y selecciona la que más le gusta para proceder con la compra[cite: 17, 18]. | [cite_start]**RF-04** (Registro de Ventas) [cite: 17, 18] |
| **5. Persistencia y Cierre** | [cite_start]La venta se procesa y queda registrada de manera permanente en los archivos del sistema[cite: 18, 20]. | [cite_start]**RF-04** y **RF-01** (Registro y Persistencia) [cite: 18, 20] |

---

> [cite_start]**Nota de Diseño:** Al programar el sistema en C, recuerda estructurar el código utilizando colecciones de datos eficientes y lógica modular simple [cite: 14, 15][cite_start], evitando funciones complejas o librerías avanzadas que no se ajusten a los objetivos actuales del taller[cite: 4].