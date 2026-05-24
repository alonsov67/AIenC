#include <stdio.h>
#include <string.h>

/*
 * Capitulo 2 - Busqueda de rutas en grafo de ciudades (en C)
 *
 * Este programa contiene DOS enfoques:
 *
 * 1) Enfoque "estilo libro" (DFS + retroceso + pila):
 *    - Busca una primera solucion factible entre origen y destino.
 *    - Usa una pila explicita para registrar la ruta actual.
 *    - Usa marcas "visitado" por arista para evitar repetir intentos.
 *
 * 2) Enfoque mejorado para ruta optima por distancia:
 *    - Recorre rutas posibles con recursion en profundidad.
 *    - Evita ciclos (no repite ciudades ya presentes en la ruta actual).
 *    - Conserva la mejor ruta encontrada (menor distancia total).
 *    - Aplica poda simple: si una ruta parcial ya supera la mejor, se corta.
 *
 * Nota sobre tecnicas:
 * - La parte (1) SI es primero en profundidad (DFS).
 * - La parte (2) NO es anchura (BFS) ni costo uniforme puro (UCS).
 *   Es DFS exhaustivo con poda por cota (branch-and-bound basico).
 */

#define MAX_VUELOS 32
#define MAX_PILA 32
#define MAX_CIUDAD 32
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

static Vuelo base_conocimiento[MAX_VUELOS];
static int total_vuelos = 0;

/* Pila para representar la ruta actual durante la busqueda */
static PasoRuta pila_rt[MAX_PILA];
static int cabeza_pila = 0;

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

/*
 * Carga la "base de conocimiento" del libro.
 * Cada vuelo se interpreta como arista dirigida: desde -> hacia.
 */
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

/*
 * unidas(desde, hacia):
 * - Retorna 0 si no hay vuelo directo.
 * - Retorna la distancia si existe arista directa.
 */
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

/*
 * Busca un vuelo de enlace saliendo de "ciudad".
 * Si lo encuentra:
 * - marca esa arista como visitada
 * - retorna su indice
 * Si no encuentra, retorna -1.
 *
 * Esta funcion implementa la idea del libro de "probar enlaces disponibles"
 * y registrar lo intentado para apoyar el retroceso.
 */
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

/*
 * DFS con retroceso y pila (estilo del libro).
 * Devuelve 1 si encuentra ruta, 0 en caso contrario.
 *
 * Flujo:
 * 1) Verifica caso meta inmediato: si actual conecta directo con destino.
 * 2) Si no, busca enlaces salientes no visitados.
 * 3) Por cada enlace:
 *    - mete ciudad destino del enlace a la pila
 *    - llama recursivamente
 *    - si falla, retrocede (saca de pila) y prueba siguiente enlace
 */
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

static int distancia_ruta_actual(void) {
    int total = 0;
    int i;
    for (i = 1; i < cabeza_pila; i++) total += pila_rt[i].distancia_desde_anterior;
    return total;
}

/*
 * -------- Version mejorada: busca ruta optima por distancia --------
 *
 * Estructuras globales para guardar la mejor solucion encontrada.
 */
static char mejor_ruta[MAX_PILA][MAX_CIUDAD];
static int mejor_pasos = 0;
static int mejor_distancia = INF;

static void copiar_mejor_ruta(void) {
    int i;
    mejor_pasos = cabeza_pila;
    for (i = 0; i < cabeza_pila; i++) {
        strncpy(mejor_ruta[i], pila_rt[i].ciudad, MAX_CIUDAD - 1);
        mejor_ruta[i][MAX_CIUDAD - 1] = '\0';
    }
}

static int ciudad_en_pila(const char *ciudad) {
    int i;
    for (i = 0; i < cabeza_pila; i++) {
        if (strcmp(pila_rt[i].ciudad, ciudad) == 0) return 1;
    }
    return 0;
}

/*
 * busca_optima_rec(actual, destino, dist_acumulada):
 * - Recorre en profundidad todas las rutas simples (sin ciclos).
 * - Si llega a destino, actualiza mejor solucion si mejora distancia.
 * - Poda por cota:
 *   si dist_acumulada >= mejor_distancia, no tiene sentido seguir.
 *
 * Importante:
 * - Este enfoque obtiene la ruta optima en este grafo porque explora
 *   alternativas y compara costo total, no porque sea BFS.
 * - Conceptualmente se acerca a "busqueda de menor costo", pero sin cola
 *   de prioridad. Aqui se hace por exploracion completa + poda.
 */
static void busca_optima_rec(const char *actual, const char *destino, int dist_acumulada) {
    int i;
    if (dist_acumulada >= mejor_distancia) return;

    if (strcmp(actual, destino) == 0) {
        mejor_distancia = dist_acumulada;
        copiar_mejor_ruta();
        return;
    }

    for (i = 0; i < total_vuelos; i++) {
        if (strcmp(base_conocimiento[i].desde, actual) == 0) {
            const char *sig = base_conocimiento[i].hacia;
            if (ciudad_en_pila(sig)) continue;

            mete_pila(sig, base_conocimiento[i].distancia);
            busca_optima_rec(sig, destino, dist_acumulada + base_conocimiento[i].distancia);
            saca_pila();
        }
    }
}

static void imprime_ruta_actual(void) {
    int i;
    for (i = 0; i < cabeza_pila; i++) {
        if (i > 0) printf(" -> ");
        printf("%s", pila_rt[i].ciudad);
    }
    printf("\nDistancia total: %d millas\n", distancia_ruta_actual());
}

static void imprime_mejor_ruta(void) {
    int i;
    for (i = 0; i < mejor_pasos; i++) {
        if (i > 0) printf(" -> ");
        printf("%s", mejor_ruta[i]);
    }
    printf("\nDistancia total optima: %d millas\n", mejor_distancia);
}

int main(void) {
    const char *origen = "New York";
    const char *destino = "Los Angeles";
    int i;

    inicia_base();

    printf("=== Capitulo 2: Busqueda de rutas (DFS + retroceso) ===\n");
    cabeza_pila = 0;
    /* La pila inicia en el origen; su distancia desde anterior es 0 */
    mete_pila(origen, 0);
    if (hay_vuelo_dfs(origen, destino)) {
        printf("Ruta encontrada por DFS (primera solucion):\n");
        imprime_ruta_actual();
    } else {
        printf("No se encontro ruta entre %s y %s.\n", origen, destino);
    }

    /* Reinicia banderas visitado para reutilizar la base */
    for (i = 0; i < total_vuelos; i++) base_conocimiento[i].visitado = 0;

    printf("\n=== Mejora: busqueda de ruta optima por distancia ===\n");
    cabeza_pila = 0;
    mejor_pasos = 0;
    mejor_distancia = INF;
    /* Reinicia recorrido para buscar la mejor ruta global */
    mete_pila(origen, 0);
    busca_optima_rec(origen, destino, 0);

    if (mejor_pasos > 0) {
        imprime_mejor_ruta();
    } else {
        printf("No se encontro ruta optima entre %s y %s.\n", origen, destino);
    }

    return 0;
}
