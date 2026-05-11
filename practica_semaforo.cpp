#include <opencv2/opencv.hpp>
#include <iostream>
#include <omp.h>

using namespace std;
using namespace cv;

int main() {
    VideoCapture cap(0, CAP_V4L2);
    cap.set(CAP_PROP_FOURCC, VideoWriter::fourcc('M','J','P','G'));
    cap.set(CAP_PROP_FRAME_WIDTH, 640);
    cap.set(CAP_PROP_FRAME_HEIGHT, 480);
    cap.set(CAP_PROP_FPS, 30);

    if (!cap.isOpened()) {
        cerr << "Error: No se pudo abrir la cámara" << endl;
        return -1;
    }

    // Calentar cámara
    Mat frame;
    for (int i = 0; i < 5; i++) { cap >> frame; waitKey(100); }

    int hilos_prueba[] = {1, 2, 4, 8, 16};
    int num_hilos = sizeof(hilos_prueba) / sizeof(hilos_prueba[0]);

    // Guardar resultados para reporte final
    double tiempos[5], fps_arr[5];
    long rojos[5], verdes[5], amarillos[5];

    for (int h = 0; h < num_hilos; h++) {
        int num_t = hilos_prueba[h];

        cout << "\n--- Probando con " << num_t << " hilo(s)... (presiona ESPACIO para continuar al siguiente) ---" << endl;

        // Modo en vivo hasta que el usuario presione ESPACIO
        while (true) {
            cap >> frame;
            if (frame.empty()) break;

            long r_count = 0, v_count = 0, a_count = 0;
            double start = omp_get_wtime();

            #pragma omp parallel for num_threads(num_t) reduction(+:r_count, v_count, a_count)
            for (int i = 0; i < frame.rows; i++) {
                for (int j = 0; j < frame.cols; j++) {
                    Vec3b &pixel = frame.at<Vec3b>(i, j);
                    if (pixel[2] > 150 && pixel[1] < 100 && pixel[0] < 100) {
                        r_count++;
                        pixel[2] = 255; pixel[1] = 255; pixel[0] = 0;
                    }
                    else if (pixel[2] < 100 && pixel[1] > 150 && pixel[0] < 100) v_count++;
                    else if (pixel[2] > 150 && pixel[1] > 150 && pixel[0] < 100) a_count++;
                }
            }

            double elapsed = omp_get_wtime() - start;
            double fps = 1.0 / elapsed;

            // Guardar última medición de este nivel de hilos
            tiempos[h] = elapsed;
            fps_arr[h] = fps;
            rojos[h] = r_count;
            verdes[h] = v_count;
            amarillos[h] = a_count;

            // Info en pantalla
            string info1 = "Hilos: " + to_string(num_t) + " | FPS: " + to_string((int)fps);
            string info2 = "R:" + to_string(r_count) + "  V:" + to_string(v_count) + "  A:" + to_string(a_count);
            string info3 = "ESPACIO = siguiente prueba";

            putText(frame, info1, Point(10, 30),  FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 255, 0), 2);
            putText(frame, info2, Point(10, 60),  FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 255, 255), 2);
            putText(frame, info3, Point(10, 460), FONT_HERSHEY_SIMPLEX, 0.6, Scalar(255, 255, 255), 1);

            imshow("Camara - Semaforo OpenMP", frame);

            if (waitKey(1) == ' ') break;
        }
    }

    destroyAllWindows();
    cap.release();

    // ── REPORTE FINAL ──────────────────────────────────────────────
    cout << "\n========================================" << endl;
    cout << "         REPORTE FINAL - RESULTADOS     " << endl;
    cout << "========================================" << endl;
    cout << left
         << setw(8)  << "Hilos"
         << setw(14) << "Tiempo(s)"
         << setw(10) << "FPS"
         << setw(10) << "Rojos"
         << setw(10) << "Verdes"
         << setw(10) << "Amarillos"
         << endl;
    cout << string(62, '-') << endl;

    for (int h = 0; h < num_hilos; h++) {
        cout << left
             << setw(8)  << hilos_prueba[h]
             << setw(14) << tiempos[h]
             << setw(10) << (int)fps_arr[h]
             << setw(10) << rojos[h]
             << setw(10) << verdes[h]
             << setw(10) << amarillos[h]
             << endl;
    }
    cout << "========================================" << endl;

    return 0;
}