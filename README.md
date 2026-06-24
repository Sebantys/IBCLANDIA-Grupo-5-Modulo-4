# Resumen de Modificaciones — IBCLandia (Módulo 4\)

## 1\. Corrección de advertencias (warnings)

El código original compilaba y funcionaba correctamente, pero presentaba **10 advertencias** al compilar. Todas eran del mismo tipo: variables declaradas pero nunca utilizadas. Se eliminaron las siguientes variables innecesarias:

En `menuZonas`:

- `capacidadMax`  
- `tematica`

En `menuAtracciones`:

- `alturaMin`, `edadMin`, `capacidadMax`, `tiempoCiclo`, `tiempoFDS`, `fastPass`, `nombre`, `estado`

Resultado: **0 errores y 0 advertencias** al compilar.

---

## 2\. Algoritmo de Ordenamiento — Selection Sort

Se agregaron **3 funciones nuevas** para ordenar atracciones según su demanda actual.

### `recolectarAtraccionesABB 3303`

Recorre el árbol binario de búsqueda (ABB) de zonas en orden (in-order) y va insertando cada atracción encontrada en un arreglo temporal de punteros. No modifica ninguna estructura existente.

### `selectionSortAtracciones 3335`

Aplica el algoritmo Selection Sort sobre el arreglo temporal. Ordena las atracciones de **mayor a menor** según la cantidad de visitantes en su fila de espera (`filaEspera->cantidad`). En cada pasada busca la atracción con más gente en fila y la coloca en la posición correspondiente.

### `mostrarAtraccionesPorFila 3366`

Orquesta las dos funciones anteriores y muestra en pantalla un ranking numerado con el nombre de cada atracción y cuántos visitantes tiene esperando. Al terminar, libera el arreglo temporal con `free`. Esta función se accede desde el menú de reportes como **opción 5**.

---

## 3\. Algoritmo de Búsqueda — Búsqueda Binaria

Se agregaron **3 funciones nuevas** para buscar visitantes por ID de forma eficiente.

### `recolectarVisitantesEnArreglo 934`

Recorre la lista enlazada de visitantes y copia los punteros a un arreglo temporal. Los visitantes se insertan en orden de ID ascendente (que es el orden natural de la lista), dejando el arreglo listo para aplicar búsqueda binaria.

### `busquedaBinariaVisitante 955`

Aplica el algoritmo de búsqueda binaria sobre el arreglo temporal. En cada iteración descarta la mitad del arreglo comparando el ID buscado con el elemento central, hasta encontrar al visitante o confirmar que no existe.

### `buscarVisitantePorIdBinaria 988`

Orquesta las dos funciones anteriores: construye el arreglo temporal, ejecuta la búsqueda binaria, libera la memoria y retorna el puntero al visitante encontrado (o NULL si no existe). Esta función se accede desde el menú de visitantes como **opción 9**.

---

## 4\. Lo que NO se modificó

- Las listas enlazadas de visitantes, atracciones y filas de espera quedan intactas.  
- El árbol binario de zonas queda intacto.  
- Ninguna función existente fue modificada en su lógica.  
- Los arreglos usados por ambos algoritmos son **100% temporales** y se liberan con `free` al finalizar cada operación.

---

## Resumen de funciones añadidas

| Función | Bloque | Qué hace |
| :---- | :---- | :---- |
| `recolectarAtraccionesABB` | Ordenamiento | Recolecta atracciones del ABB en un arreglo temporal |
| `selectionSortAtracciones` | Ordenamiento | Ordena el arreglo por tamaño de fila de espera |
| `mostrarAtraccionesPorFila` | Ordenamiento | Muestra el ranking de atracciones por demanda |
| `recolectarVisitantesEnArreglo` | Búsqueda | Copia visitantes de la lista enlazada a un arreglo temporal |
| `busquedaBinariaVisitante` | Búsqueda | Aplica búsqueda binaria sobre el arreglo por ID |
| `buscarVisitantePorIdBinaria` | Búsqueda | Orquesta la búsqueda y retorna el visitante encontrado |

## Otros Detalles:

El código original tenía 4036 líneas, con las nuevas modificaciones se incrementó a 4249 líneas.

Se modificó el menú para que muestre solo la opción crear parque, puesto que la versión anterior mostraba todas las opciones disponibles pero no permitía utilizarlas si no se creaba antes el parque.
