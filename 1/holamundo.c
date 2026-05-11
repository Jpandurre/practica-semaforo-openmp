/**
 * Nombre: holamundo.c
 * Objetivo: Mi primer programa en OpenMP
 * Autor: Juan Pablo Pandur Reyes
 * Fecha: 27 de abril de 2026
 */

# include <stdio.h>
# include <omp.h>

int main() {
    // Asignamos el numero de hilos
    omp_set_num_threads(12);
    //SECCIÓN QUE SE EJECUTA EN UN SOLO HILO
    printf("--Inicia sección secuencial del código...--\n");

    // Inicia la sección paralela
    printf("--Inicia sección paralela del código...--\n");
    #pragma omp parallel
    {
    printf("Hello from thread %d out of %d threads\n",
    omp_get_thread_num(), omp_get_num_threads());
    }
    // Aqui termina la sección paralela
    return 0;
}
