#include <stdio.h>
#include <string.h>

/*
 * Capitulo 2 - Version 1.6
 * Menu interactivo:
 * 1) DFS + retroceso + pila (primera solucion)
 * 2) UCS/Dijkstra (menor costo)
 *
 * Permite ingresar ciudad origen y destino por teclado.
 */

#define MAX_VUELOS 32
#define MAX_PILA 32
#define MAX_CIUDAD 64
#define MAX_NODOS 32
#define INF 1000000000

typedef struct {
    char desde[MAX_CIUDAD];
    char hacia[MAX_CIUDAD];
    int distancia;
    int visitado;
} Vuelo;

typedef struct {
    char ciudad[MAX_CIUDAD];
    int distancia_desde_anterior;
} PasoRuta;

typedef struct {
    char nombre[MAX_CIUDAD];
} NodoCiudad;

static Vuelo base_conocimiento[MAX_VUELOS];
static int total_vuelos = 0;

static PasoRuta pila_rt[MAX_PILA];
static int cabeza_pila = 0;

static NodoCiudad nodos[MAX_NODOS];
static int total_nodos = 0;

static void limpiar_salto(char *s) {
    size_t n = strlen(s);
    if (n > 0 && s[n - 1] == '\n') s[n - 1] = '\0';
}

static void mete_pila(const char *ciudad, int distancia_desde_anterior) {
    if (cabeza_pila >= MAX_PILA) return;
    strncpy(pila_rt[cabeza_pila].ciudad, ciudad, MAX_CIUDAD - 1);
    pila_rt[cabeza_pila].ciudad[MAX_CIUDAD - 1] = '\0';
    pila_rt[cabeza_pila].distancia_desde_anterior = distancia_desde_anterior;
    cabeza_pila++;
}

static void saca_pila(void) {
    if (cabeza_pila > 0) cabeza_pila--;
}

static void agregar_vuelo(const char *desde, const char *hacia, int distancia) {
    if (total_vuelos >= MAX_VUELOS) return;
    strncpy(base_conocimiento[total_vuelos].desde, desde, MAX_CIUDAD - 1);
    base_conocimiento[total_vuelos].desde[MAX_CIUDAD - 1] = '\0';
    strncpy(base_conocimiento[total_vuelos].hacia, hacia, MAX_CIUDAD - 1);
    base_conocimiento[total_vuelos].hacia[MAX_CIUDAD - 1] = '\0';
    base_conocimiento[total_vuelos].distancia = distancia;
    base_conocimiento[total_vuelos].visitado = 0;
    total_vuelos++;
}

static void inicia_base(void) {
    total_vuelos = 0;
    agregar_vuelo("New York", "Chicago", 1000);
    agregar_vuelo("Chicago", "Denver", 1000);
    agregar_vuelo("New York", "Toronto", 800);
    agregar_vuelo("New York", "Denver", 1900);
    agregar_vuelo("Toronto", "Calgary", 1500);
    agregar_vuelo("Toronto", "Los Angeles", 1800);
    agregar_vuelo("Toronto", "Chicago", 500);
    agregar_vuelo("Denver", "Urbana", 1000);
    agregar_vuelo("Denver", "Houston", 1500);
    agregar_vuelo("Houston", "Los Angeles", 1500);
    agregar_vuelo("Denver", "Los Angeles", 1000);
}

static void reinicia_visitados(void) {
    int i;
    for (i = 0; i < total_vuelos; i++) base_conocimiento[i].visitado = 0;
}

static int ciudad_existe(const char *ciudad) {
    int i;
    for (i = 0; i < total_vuelos; i++) {
        if (strcmp(base_conocimiento[i].desde, ciudad) == 0 ||
            strcmp(base_conocimiento[i].hacia, ciudad) == 0) {
            return 1;
        }
    }
    return 0;
}

static int unidas(const char *desde, const char *hacia) {
    int i;
    for (i = 0; i < total_vuelos; i++) {
        if (strcmp(base_conocimiento[i].desde, desde) == 0 &&
            strcmp(base_conocimiento[i].hacia, hacia) == 0) {
            return base_conocimiento[i].distancia;
        }
    }
    return 0;
}

static int encuentra_enlace(const char *ciudad) {
    int i;
    for (i = 0; i < total_vuelos; i++) {
        if (strcmp(base_conocimiento[i].desde, ciudad) == 0 &&
            base_conocimiento[i].visitado == 0) {
            base_conocimiento[i].visitado = 1;
            return i;
        }
    }
    return -1;
}

static int hay_vuelo_dfs(const char *actual, const char *destino) {
    int d = unidas(actual, destino);
    if (d > 0) {
        mete_pila(destino, d);
        return 1;
    }

    while (1) {
        int idx = encuentra_enlace(actual);
        if (idx < 0) return 0;
        mete_pila(base_conocimiento[idx].hacia, base_conocimiento[idx].distancia);
        if (hay_vuelo_dfs(base_conocimiento[idx].hacia, destino)) return 1;
        saca_pila();
    }
}

static int distancia_ruta_pila(void) {
    int total = 0;
    int i;
    for (i = 1; i < cabeza_pila; i++) total += pila_rt[i].distancia_desde_anterior;
    return total;
}

static void imprime_pila_ruta(void) {
    int i;
    for (i = 0; i < cabeza_pila; i++) {
        if (i > 0) printf(" -> ");
        printf("%s", pila_rt[i].ciudad);
    }
    printf("\nDistancia total: %d millas\n", distancia_ruta_pila());
}

static int indice_ciudad(const char *ciudad) {
    int i;
    for (i = 0; i < total_nodos; i++) {
        if (strcmp(nodos[i].nombre, ciudad) == 0) return i;
    }
    return -1;
}

static int asegura_ciudad(const char *ciudad) {
    int idx = indice_ciudad(ciudad);
    if (idx >= 0) return idx;
    if (total_nodos >= MAX_NODOS) return -1;
    strncpy(nodos[total_nodos].nombre, ciudad, MAX_CIUDAD - 1);
    nodos[total_nodos].nombre[MAX_CIUDAD - 1] = '\0';
    total_nodos++;
    return total_nodos - 1;
}

static void construir_nodos(void) {
    int i;
    total_nodos = 0;
    for (i = 0; i < total_vuelos; i++) {
        asegura_ciudad(base_conocimiento[i].desde);
        asegura_ciudad(base_conocimiento[i].hacia);
    }
}

static void reconstruye_e_imprime_ruta_ucs(int prev[], int origen, int destino, int dist[]) {
    int ruta_idx[MAX_NODOS];
    int count = 0;
    int at = destino;

    while (at != -1 && count < MAX_NODOS) {
        ruta_idx[count++] = at;
        at = prev[at];
    }

    if (count == 0 || ruta_idx[count - 1] != origen) {
        printf("No se pudo reconstruir ruta.\n");
        return;
    }

    while (count > 0) {
        int idx = ruta_idx[count - 1];
        printf("%s", nodos[idx].nombre);
        count--;
        if (count > 0) printf(" -> ");
    }
    printf("\nDistancia total optima: %d millas\n", dist[destino]);
}

static int busca_menor_costo_ucs(const char *origen_txt, const char *destino_txt) {
    int dist[MAX_NODOS];
    int prev[MAX_NODOS];
    int cerrado[MAX_NODOS];
    int i, j, origen, destino;

    construir_nodos();
    origen = indice_ciudad(origen_txt);
    destino = indice_ciudad(destino_txt);
    if (origen < 0 || destino < 0) return 0;

    for (i = 0; i < total_nodos; i++) {
        dist[i] = INF;
        prev[i] = -1;
        cerrado[i] = 0;
    }
    dist[origen] = 0;

    for (;;) {
        int actual = -1;
        int mejor = INF;

        for (i = 0; i < total_nodos; i++) {
            if (!cerrado[i] && dist[i] < mejor) {
                mejor = dist[i];
                actual = i;
            }
        }

        if (actual == -1) break;
        if (actual == destino) break;
        cerrado[actual] = 1;

        for (j = 0; j < total_vuelos; j++) {
            if (strcmp(base_conocimiento[j].desde, nodos[actual].nombre) == 0) {
                int sig = indice_ciudad(base_conocimiento[j].hacia);
                int nuevo;
                if (sig < 0 || cerrado[sig]) continue;
                nuevo = dist[actual] + base_conocimiento[j].distancia;
                if (nuevo < dist[sig]) {
                    dist[sig] = nuevo;
                    prev[sig] = actual;
                }
            }
        }
    }

    if (dist[destino] >= INF) return 0;
    reconstruye_e_imprime_ruta_ucs(prev, origen, destino, dist);
    return 1;
}

static void imprimir_ciudades_disponibles(void) {
    int i, j, ya;
    char mostradas[MAX_NODOS][MAX_CIUDAD];
    int total = 0;

    printf("Ciudades disponibles:\n");
    for (i = 0; i < total_vuelos; i++) {
        ya = 0;
        for (j = 0; j < total; j++) {
            if (strcmp(mostradas[j], base_conocimiento[i].desde) == 0) {
                ya = 1;
                break;
            }
        }
        if (!ya && total < MAX_NODOS) {
            strncpy(mostradas[total], base_conocimiento[i].desde, MAX_CIUDAD - 1);
            mostradas[total][MAX_CIUDAD - 1] = '\0';
            total++;
        }

        ya = 0;
        for (j = 0; j < total; j++) {
            if (strcmp(mostradas[j], base_conocimiento[i].hacia) == 0) {
                ya = 1;
                break;
            }
        }
        if (!ya && total < MAX_NODOS) {
            strncpy(mostradas[total], base_conocimiento[i].hacia, MAX_CIUDAD - 1);
            mostradas[total][MAX_CIUDAD - 1] = '\0';
            total++;
        }
    }

    for (i = 0; i < total; i++) {
        printf("- %s\n", mostradas[i]);
    }
}

int main(void) {
    char origen[MAX_CIUDAD];
    char destino[MAX_CIUDAD];
    int opcion = 0;

    inicia_base();

    printf("=== Capitulo 2 - Version 1.6 ===\n");
    printf("Busqueda de rutas entre ciudades\n\n");
    imprimir_ciudades_disponibles();
    printf("\n");

    printf("Ingresa ciudad origen (ej: New York): ");
    if (!fgets(origen, sizeof(origen), stdin)) return 1;
    limpiar_salto(origen);

    printf("Ingresa ciudad destino (ej: Los Angeles): ");
    if (!fgets(destino, sizeof(destino), stdin)) return 1;
    limpiar_salto(destino);

    if (!ciudad_existe(origen) || !ciudad_existe(destino)) {
        printf("\nError: ciudad origen o destino no existe en la base de conocimiento.\n");
        return 1;
    }

    printf("\nElige tecnica de busqueda:\n");
    printf("1) DFS + retroceso (primera solucion)\n");
    printf("2) UCS/Dijkstra (menor costo)\n");
    printf("3) Ambas\n");
    printf("Opcion: ");
    if (scanf("%d", &opcion) != 1) {
        printf("Entrada invalida.\n");
        return 1;
    }

    if (opcion == 1 || opcion == 3) {
        reinicia_visitados();
        cabeza_pila = 0;
        mete_pila(origen, 0);
        printf("\n--- Resultado DFS ---\n");
        if (hay_vuelo_dfs(origen, destino)) {
            imprime_pila_ruta();
        } else {
            printf("No se encontro ruta entre %s y %s.\n", origen, destino);
        }
    }

    if (opcion == 2 || opcion == 3) {
        printf("\n--- Resultado UCS/Dijkstra ---\n");
        if (!busca_menor_costo_ucs(origen, destino)) {
            printf("No se encontro ruta entre %s y %s.\n", origen, destino);
        }
    }

    if (opcion < 1 || opcion > 3) {
        printf("\nOpcion no valida.\n");
        return 1;
    }

    return 0;
}
