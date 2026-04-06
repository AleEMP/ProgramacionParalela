#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char** argv) {
    int rank, size;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size < 2) {
        if (rank == 0) {
            printf("Error: Este programa necesita al menos 2 procesos\n");
        }
        MPI_Finalize();
        return 0;
    }

    //IP 
    char ip[50] = "IP_Desconocida";
    FILE *fp = popen("hostname -I | awk '{print $1}'", "r");
    if (fp != NULL) {
        fgets(ip, sizeof(ip)-1, fp);
        pclose(fp);
        ip[strcspn(ip, "\n")] = 0; 
    }

    // MAESTRO 
    if (rank == 0) {
        printf("[IP: %s] Soy el Maestro. Asignando tareas...\n", ip);
        int total_suma = 0;

        for (int i = 1; i < size; i++) {
            int numero_a_enviar = i * 10; 
            MPI_Send(&numero_a_enviar, 1, MPI_INT, i, 0, MPI_COMM_WORLD);
            printf("[IP: %s] Maestro: Envie el numero %d al Trabajador %d\n", ip, numero_a_enviar, i);
        }

        for (int i = 1; i < size; i++) {
            int resultado_recibido;
            MPI_Recv(&resultado_recibido, 1, MPI_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            printf("[IP: %s] Maestro: Recibi el resultado %d del Trabajador %d\n", ip, resultado_recibido, i);
            total_suma += resultado_recibido;
        }

        printf("--- RESULTADO FINAL ---\n");
        printf("[IP: %s] Maestro: La suma total de los resultados es %d\n", ip, total_suma);

    } 
    // TRABAJADOR 
    else {
        int numero_recibido;
        MPI_Recv(&numero_recibido, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        int resultado = numero_recibido * 2;
        printf("  -> [IP: %s] Trabajador %d: Recibi %d, calcule su doble (%d) y lo envio de vuelta\n", ip, rank, numero_recibido, resultado);
        MPI_Send(&resultado, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}