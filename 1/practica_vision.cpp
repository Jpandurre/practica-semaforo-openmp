#include <opencv2/opencv.hpp>
#include <iostream>
#include <omp.h>

using namespace std;
using namespace cv;

int main() {
    // Carga de imagen en modo color (BGR)
    Mat img = imread("input_signal.jpg", IMREAD_COLOR);
    if (img.empty()) {
        cerr << "Error: No se encontró la imagen 'input_signal.jpg'" << endl;
        return -1;
    }

    int rows = img.rows;
    int cols = img.cols;
    int thread_counts[] = {1, 4, 8};

    cout << "Resolución de imagen: " << cols << "x" << rows << endl;

    for (int num_t : thread_counts) {
        int red_pixels = 0;
        double start = omp_get_wtime();

        // PARALELIZACIÓN: Distribución de filas entre hilos
        #pragma omp parallel for num_threads(num_t) reduction(+:red_pixels)
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                // Acceso al píxel (i = fila, j = columna)
                Vec3b pixel = img.at<Vec3b>(i, j);

                // Filtro: Rojo > 150, Verde < 100, Azul < 100
                if (pixel[2] > 150 && pixel[1] < 100 && pixel[0] < 100) {
                    red_pixels++;
                }
            }
        }

        double end = omp_get_wtime();
        double time_proc = end - start;
        double fps = 1.0 / time_proc;

        cout << ">>> RESULTADOS CON " << num_t << " HILO(S):" << endl;
        cout << "Tiempo: " << time_proc << " s" << endl;
        cout << "FPS: " << fps << endl;
        cout << "Píxeles detectados: " << red_pixels << endl;
    }

    cout << "\n========== SECCIÓN 2: MODIFICACIÓN DE COLORES ==========" << endl;
    cout << "Rojo se mantiene, Blanco se cambia a Amarillo" << endl << endl;

    for (int num_t : thread_counts) {
        // Crear copia de la imagen para modificar
        Mat img_modified = img.clone();

        double start = omp_get_wtime();

        // PARALELIZACIÓN: Recorrer y modificar píxeles
        #pragma omp parallel for num_threads(num_t) collapse(2)
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                Vec3b pixel = img_modified.at<Vec3b>(i, j);

                // Si es BLANCO (RGB altos) -> cambiar a AMARILLO
                // En OpenCV es BGR, así que: B=0, G=255, R=255 para amarillo
                if (pixel[2] > 200 && pixel[1] > 200 && pixel[0] > 200) {
                    // Cambiar a AMARILLO: B=0, G=255, R=255
                    img_modified.at<Vec3b>(i, j) = Vec3b(0, 255, 255);
                }
                // Si es ROJO -> mantener
                // No es necesario hacer nada, ya que se mantiene como está
            }
        }

        double end = omp_get_wtime();
        double time_proc = end - start;
        double fps = 1.0 / time_proc;

        cout << ">>> RESULTADOS CON " << num_t << " HILO(S):" << endl;
        cout << "Tiempo: " << time_proc << " s" << endl;
        cout << "FPS: " << fps << endl;

        // Guardar imagen modificada
        string output_name = "output_" + to_string(num_t) + "hilos.jpg";
        imwrite(output_name, img_modified);
        cout << "Imagen guardada: " << output_name << endl << endl;
    }

    return 0;
}