[README.md](https://github.com/user-attachments/files/30146048/README.md)

#  Compresor de Archivos por Codificación Huffman

![C](https://img.shields.io/badge/Language-C%20%28Puro%29-blue.svg)
![University](https://img.shields.io/badge/Universidad-Monteávila-orange.svg)
![Faculty](https://img.shields.io/badge/Facultad-Ingenier%C3%ADa%20Mecatr%C3%B3nica-red.svg)
![Semester](https://img.shields.io/badge/Semestre-II%20Semestre-green.svg)

Proyecto académico para la materia **Algoritmos y Estructuras de Datos** centrado en la optimización del almacenamiento y la eficiencia en la transmisión de datos mediante compresión sin pérdida.

---

##  Objetivo del Proyecto

El objetivo principal es desarrollar una aplicación de consola en **lenguaje C puro** que permita al usuario comprimir y descomprimir archivos de texto plano (`.txt`) mediante el algoritmo de **codificación de Huffman**. 

El sistema procesa el archivo original en tiempo real, generando un archivo binario empaquetado optimizado (`.huff`) que reduce significativamente su peso en disco. Además, ofrece la capacidad de revertir el proceso para recuperar el archivo original con un 100% de fidelidad y garantizando la ausencia total de errores o fugas de memoria.

---

##  Relevancia del Proyecto

Este proyecto aborda uno de los pilares fundamentales de la ciencia de la computación: la gestión de recursos de bajo nivel y la viabilidad industrial.

*   **Optimización de Estructuras:** Demuestra cómo el uso estratégico de estructuras de datos no lineales (como los árboles binarios de prioridad) permite reducir el espacio físico que ocupa la información sin perder un solo bit de contenido.
*   **Gestión de Memoria y Bajo Nivel:** Al desarrollarse estrictamente en C sin librerías de alto nivel, el proyecto obliga a implementar soluciones reales de gestión de memoria dinámica (`malloc` y `free`), control de punteros y manipulación de archivos binarios a nivel de bits. Esto emula las bases algorítmicas de tecnologías globales y cotidianas como los formatos **ZIP, RAR, MP3 y JPEG**.

---

##  Alcance y Resultados Esperados

El sistema está estructurado en los siguientes módulos fundamentales:

1.  ** Interfaz de Usuario por Consola (CLI):** Un menú textual interactivo, limpio y robusto que guía al usuario paso a paso entre las opciones de compresión, descompresión y visualización de estadísticas.
2.  ** Módulo de Análisis de Frecuencias:** Lee el archivo de texto de entrada, calcula la frecuencia exacta de cada carácter y los ordena eficientemente mediante un algoritmo propio de ordenamiento (como *Merge Sort* o *Quick Sort*).
3.  ** Construcción del TAD Árbol de Huffman:** Creación dinámica de un árbol binario balanceado por prioridades utilizando nodos enlazados por punteros. Las ramas de la izquierda representan el bit `0` y las de la derecha el bit `1`.
4.  ** Generación del Archivo Comprimido:** Escritura física de un archivo binario final (`.huff`) que contiene la cabecera (la tabla de frecuencias necesaria para reconstruir el árbol) y el cuerpo del texto codificado bit a bit.
5.  ** Módulo de Descompresión:** Un motor inverso que lee el archivo `.huff`, reconstruye la estructura del árbol en la memoria dinámica y traduce la cadena de bits de vuelta al texto original en español o cualquier idioma.
6.  ** Reporte de Eficiencia y Memoria:** Al finalizar cada proceso, la consola muestra de forma transparente el porcentaje de compresión alcanzado (ej. *"Archivo reducido en un 45%"*) y garantiza un cierre limpio del programa con el 100% de la memoria liberada (cero *memory leaks*).

---

##  Datos del Proyecto

*   **Fecha:** Caracas, 9 de junio 2026
*   **Institución:** Universidad Monteávila
*   **Facultad:** Ingeniería Mecatrónica
*   **Materia:** Algoritmos y Estructuras de Datos (II Semestre)
*   **Profesores:**
    *   Jesús Urbano
    *   Domingo Vargas
*   **Estudiante:**
    *   George Lee
