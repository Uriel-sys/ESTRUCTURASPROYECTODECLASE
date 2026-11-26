#include <stdio.h>

typedef struct {
    char nombre[30];
    int bonus;
    int vigencia;
} Cancion;

typedef struct {
    char nombre[30];
    int popularidad;
    int energia;
    int energia_max;
    int fans;
    Cancion *cancion;
} Idol;

typedef struct {
    char nombre[30];
    Idol miembros[4];
    int n;
    Idol *lider;
} Grupo;

void mostrar(const Idol *id) {
    if (id == NULL) return;
    printf("Nombre: %s\n", id->nombre);
    printf("Popularidad: %d\n", id->popularidad);
    printf("Energia: %d/%d\n", id->energia, id->energia_max);
    printf("Fans: %d\n", id->fans);
    if (id->cancion != NULL) {
        printf("Cancion: %s, Bonus: +%d, Vigencia: %d\n", id->cancion->nombre, id->cancion->bonus, id->cancion->vigencia);
    } else {
        printf("Cancion asignada: Ninguno\n");
    }
}

int esta_activa(const Idol *i) {
    if (i == NULL) return 0;
    return (i->energia > 0) ? 1 : 0;
}

int limitar(int valor, int minimo, int maximo) {
    if (valor < minimo) return minimo;
    if (valor > maximo) return maximo;
    return valor;
}

void ensayar(Idol *i) {
    if (i == NULL) return;
    i->popularidad += 5;
    i->energia = limitar(i->energia - 20, 0, i->energia_max);
}

void descansar(Idol *i) {
    if (i == NULL) return;
    i->energia = limitar(i->energia + 30, 0, i->energia_max);
}

int colaboracion(Idol *a, Idol *b) {
    if (a == NULL || b == NULL || a == b) {
        return 0;
    }
    a->popularidad += 10;
    a->energia = limitar(a->energia - 15, 0, a->energia_max);
    b->popularidad += 10;
    b->energia = limitar(b->energia - 15, 0, b->energia_max);
    printf("Colaboracion exitosa entre %s y %s\n", a->nombre, b->nombre);
    return 1;
}

void ensayar_por_valor(Idol i) {
    i.popularidad += 5;
    i.energia = limitar(i.energia - 20, 0, i.energia_max);
    printf("Popularidad: %d, Energia: %d\n", i.popularidad, i.energia);
}

void asignar_cancion(Idol *i, Cancion *c) {
    if (i == NULL) return;
    i->cancion = c;
}

int popularidad_total(const Idol *i) {
    if (i == NULL) return 0;
    if (i->cancion != NULL && i->cancion->vigencia > 0) {
        return i->popularidad + i->cancion->bonus;
    }
    return i->popularidad;
}

int cambiar_lider(Grupo *g, Idol *nueva) {
    if (g == NULL || nueva == NULL || g->n <= 0 || g->n > 4) {
        return 0;
    }
    Idol *inicio = g->miembros;
    Idol *fin = g->miembros + g->n;
    if (nueva < inicio || nueva >= fin) {
        return 0;
    }
    g->lider = nueva;
    return 1;
}

void mostrar_grupo(const Grupo *g) {
    if (g == NULL) {
        printf("Grupo no valido (NULL).\n");
        return;
    }
    printf("\n=== Grupo: %s (Integrantes: %d) ===\n", g->nombre, g->n);
    const Idol *p = g->miembros;
    const Idol *fin = g->miembros + g->n;
    while (p < fin) {
        mostrar(p);
        printf("----------------------------------\n");
        p++;
    }
}

void mostrar_grupo_inverso(const Grupo *g) {
    if (g == NULL || g->n <= 0) {
        printf("Grupo no valido o sin integrantes.\n");
        return;
    }
    printf("\n=== Grupo (orden inverso): %s ===\n", g->nombre);
    const Idol *p = g->miembros + g->n - 1;
    while (p >= g->miembros) {
        mostrar(p);
        printf("----------------------------------\n");
        if (p == g->miembros) break;
        p--;
    }
}

int contar_activas(const Grupo *g) {
    if (g == NULL || g->n <= 0) {
        return 0;
    }
    int activas = 0;
    const Idol *p = g->miembros;
    const Idol *fin = g->miembros + g->n;
    while (p < fin) {
        if (esta_activa(p)) {
            activas++;
        }
        p++;
    }
    return activas;
}

Idol *idol_mas_cansada(Grupo *g) {
    if (g == NULL || g->n <= 0 || g->n > 4) {
        return NULL;
    }
    Idol *mas_cansada = g->miembros;
    Idol *p = g->miembros + 1;
    Idol *fin = g->miembros + g->n;
    while (p < fin) {
        if (p->energia < mas_cansada->energia) {
            mas_cansada = p;
        }
        p++;
    }
    return mas_cansada;
}

void mostrar_cancion_lider(const Grupo *g) {
    if (g == NULL) {
        printf("No hay grupo disponible.\n");
        return;
    }
    if (g->lider == NULL) {
        printf("El grupo %s no tiene lider asignada.\n", g->nombre);
        return;
    }
    if (g->lider->cancion == NULL) {
        printf("La lider %s no tiene cancion asignada.\n", g->lider->nombre);
        return;
    }
    printf("Cancion de la lider (%s): %s (Bonus: +%d, Vigencia: %d)\n",
           g->lider->nombre,
           g->lider->cancion->nombre,
           g->lider->cancion->bonus,
           g->lider->cancion->vigencia);
}

void dar_concierto(Grupo *g) {
    if (g == NULL || g->n <= 0 || g->n > 4) {
        return;
    }
    printf("\n--- Concierto del grupo %s ---\n", g->nombre);
    Idol *p = g->miembros;
    Idol *fin = g->miembros + g->n;
    while (p < fin) {
        if (esta_activa(p)) {
            int pop_tot = popularidad_total(p);
            int fans_ganados = pop_tot * 10;
            p->fans += fans_ganados;
            p->energia = limitar(p->energia - 25, 0, p->energia_max);
            printf("%s gano %d fans (total: %d) | Energia: %d/%d\n",
                   p->nombre, fans_ganados, p->fans, p->energia, p->energia_max);
            if (p->cancion != NULL && p->cancion->vigencia > 0) {
                p->cancion->vigencia--;
                if (p->cancion->vigencia == 0) {
                    printf("Aviso: la cancion '%s' ya no esta vigente.\n", p->cancion->nombre);
                }
            }
        }
        p++;
    }
}

void preparar_presentacion(Grupo *g) {
    if (g == NULL) {
        printf("No se puede preparar presentacion: grupo NULL.\n");
        return;
    }
    Idol *cansada = idol_mas_cansada(g);
    if (cansada != NULL) {
        printf("Descansando a la integrante mas cansada: %s (Energia previa: %d)\n",
               cansada->nombre, cansada->energia);
        descansar(cansada);
        printf("Energia tras descansar: %d/%d\n", cansada->energia, cansada->energia_max);
    }
    dar_concierto(g);
    printf("\n=== Resumen de presentacion: %s ===\n", g->nombre);
    printf("Integrantes activas: %d de %d\n", contar_activas(g), g->n);
    mostrar_cancion_lider(g);
    mostrar_grupo(g);
}

int main(void) {
    Cancion discos[2] = {
        {"Starlight", 10, 3},
        {"Nova", 5, 6}
    };
    Idol jennie = {"Jennie", 50, 100, 100, 12000, NULL};
    Idol rose = {"Rose", 40, 90, 100, 10000, NULL};
    Idol *p = &jennie;

    printf("\n--Registro de canciones--\n");
    for (int c = 0; c < 2; c++) {
        printf("Cancion: %s, Bonus: +%d, Vigencia: %d\n", discos[c].nombre, discos[c].bonus, discos[c].vigencia);
    }

    printf("\n--Prueba quitatelo y pontelo de canciones--\n");
    asignar_cancion(&jennie, &discos[0]);
    printf("-> Despues de asignar 'Starlight' a Jennie:\n");
    mostrar(&jennie);
    asignar_cancion(&rose, &discos[0]);
    printf("\n-> Despues de asignar la MISMA cancion ('Starlight') a Rose:\n");
    mostrar(&rose);
    asignar_cancion(&jennie, NULL);
    printf("\n-> Despues de quitarle la cancion a Jennie:\n");
    mostrar(&jennie);
    asignar_cancion(NULL, &discos[1]);

    printf("\n--Memoria--\n");
    printf("Direccion de jennie: %p\n", (void*)&jennie);
    printf("Direccion de p: %p\n", (void*)p);

    printf("\n--Demostracion de paso de valor y apuntador--\n");
    printf("Estado inicial->Popularidad:%d,Energia:%d\n", jennie.popularidad, jennie.energia);
    printf("1.Demostracion de Paso por Valor:\n");
    ensayar_por_valor(jennie);
    printf("Popularidad:%d,Energia:%d\n", jennie.popularidad, jennie.energia);
    printf("2.Demostracion de Paso por Apuntador:\n");
    ensayar(&jennie);
    printf("Popularidad: %d, Energia: %d\n", jennie.popularidad, jennie.energia);

    printf("\n--PRUEBA DE ENSAYO (20 veces)--\n");
    printf("Popularidad inicial: %d, Energia inicial: %d\n", jennie.popularidad, jennie.energia);

    for (int j = 0; j < 20; j++) {
        ensayar(&jennie);
    }

    printf("Despues de 20 ensayos -> Popularidad: %d, Energia: %d\n", jennie.popularidad, jennie.energia);

    printf("\n--PRUEBA DESCANSAR--\n");
    printf("Energia antes de descansar: %d\n", jennie.energia);

    for (int j = 0; j < 20; j++) {
        descansar(&jennie);
    }

    printf("Energia despues de descansar 20 veces: %d\n", jennie.energia);

    printf("\n--Registro de integrante (jennie con cancion)--\n");
    mostrar(&jennie);
    printf("\n--Registro de integrante (rose con cancion)--\n");
    mostrar(&rose);

    printf("\n--Registro de Integrante--\n");
    printf("Nombre: %s\n", jennie.nombre);
    printf("Popularidad: %d\n", jennie.popularidad);
    printf("Energia: %d/%d\n", jennie.energia, jennie.energia_max);
    printf("Fans: %d\n", jennie.fans + (*p).fans - p->fans);

    printf("\n--Prueba de Limitar--\n");
    printf("limitar(50, 0, 100) = %d\n", limitar(50, 0, 100));
    printf("limitar(-5, 0, 100) = %d\n", limitar(-5, 0, 100));
    printf("limitar(150, 0, 100) = %d\n", limitar(150, 0, 100));

    printf("\n--ESTADO DE ACTIVIDAD--\n");
    printf("Energia: %d -> Estado activa: %d\n", jennie.energia, esta_activa(&jennie));
    jennie.energia = 1;
    printf("Energia: %d -> Estado activa: %d\n", jennie.energia, esta_activa(&jennie));
    jennie.energia = 0;
    printf("Energia: %d -> Estado activa: %d\n", jennie.energia, esta_activa(&jennie));

    printf("\n--Prueba de Colaboracion--\n");
    printf("1. Colaboracion jennie y jennie: %d\n", colaboracion(&jennie, &jennie));
    printf("2. Colaboracion rose y rose: %d\n", colaboracion(NULL, &rose));
    printf("3. Colaboracion valida (jennie y rose):\n");
    int exito = colaboracion(&jennie, &rose);
    printf("Resultado retorno: %d\n", exito);

    printf("\n--Estado tras colaboracion--\n");
    mostrar(&jennie);
    mostrar(&rose);

    printf("\n--Duelo de Ensayos por Turnos--\n");
    jennie.energia = 100;
    rose.energia = 100;

    Idol *turno = &jennie;
    Idol *otra = &rose;
    Idol *temp = NULL;

    int ronda = 1;
    while (esta_activa(turno) && esta_activa(otra)) {
        printf("Ronda %d: Le toca ensayar a %s (Energia previa: %d)\n", ronda, turno->nombre, turno->energia);
        ensayar(turno);
        printf("  -> Energia despues de ensayar: %d\n", turno->energia);

        temp = turno;
        turno = otra;
        otra = temp;
        ronda++;
    }

    printf("\n---Resultado del duelo---\n");
    if (esta_activa(&jennie)) {
        printf("%s conserva energia (%d) y gana el duelo\n", jennie.nombre, jennie.energia);
    } else if (esta_activa(&rose)) {
        printf("%s conserva energia (%d) y gana el duelo\n", rose.nombre, rose.energia);
    } else {
        printf("Ambas integrantes se quedaron sin energia al mismo tiempo.\n");
    }

    printf("\n--Sprint 3 y 4: HU-15 a HU-24--\n");
    Grupo lumina = {
        "Lumina",
        {
            {"Jisoo", 55, 45, 100, 15000, NULL},
            {"Lisa", 65, 80, 100, 18000, NULL},
            {"Minji", 50, 0, 100, 9000, NULL}
        },
        3,
        NULL
    };

    asignar_cancion(&lumina.miembros[0], &discos[0]);
    asignar_cancion(&lumina.miembros[1], &discos[0]);
    asignar_cancion(&lumina.miembros[2], &discos[1]);

    printf("Popularidad total Jisoo (vigente): %d\n", popularidad_total(&lumina.miembros[0]));
    discos[0].vigencia = 0;
    printf("Popularidad total Jisoo (vigencia 0): %d\n", popularidad_total(&lumina.miembros[0]));
    printf("Popularidad total Lisa (vigencia 0): %d\n", popularidad_total(&lumina.miembros[1]));
    discos[0].vigencia = 3;

    Idol ajena = {"Karina", 70, 100, 100, 20000, NULL};
    printf("Cambiar lider a ajena: %d\n", cambiar_lider(&lumina, &ajena));
    printf("Cambiar lider a NULL: %d\n", cambiar_lider(&lumina, NULL));
    printf("Cambiar lider a indice 3 (fuera de n): %d\n", cambiar_lider(&lumina, &lumina.miembros[3]));
    printf("Cambiar lider a miembros[0]: %d\n", cambiar_lider(&lumina, &lumina.miembros[0]));
    if (lumina.lider != NULL) {
        printf("Fans de la lider actual: %d\n", lumina.lider->fans);
    }

    printf("\n--Equivalencia arreglo y apuntador (HU-22)--\n");
    for (int idx = 0; idx < lumina.n; idx++) {
        printf("idx %d -> &g.miembros[%d]: %p | g.miembros + %d: %p\n",
               idx, idx, (void*)&lumina.miembros[idx], idx, (void*)(lumina.miembros + idx));
    }

    mostrar_grupo(&lumina);
    mostrar_grupo_inverso(&lumina);
    printf("Integrantes activas: %d\n", contar_activas(&lumina));

    mostrar_cancion_lider(&lumina);
    lumina.lider = NULL;
    mostrar_cancion_lider(&lumina);
    cambiar_lider(&lumina, &lumina.miembros[0]);
    asignar_cancion(&lumina.miembros[0], NULL);
    mostrar_cancion_lider(&lumina);
    asignar_cancion(&lumina.miembros[0], &discos[0]);

    preparar_presentacion(&lumina);
    preparar_presentacion(&lumina);

    return 0;
}