#include <stdio.h>
#include <string.h>

#define MAX_CONTATTI 100


struct Contatto {
    char nome[30];
    char cognome[30];
    char telefono[15];
};

// Prototipi delle funzioni
void aggiungiContatto(struct Contatto rubrica[], int *n);
void visualizzaContatti(struct Contatto rubrica[], int n);
void cercaContatto(struct Contatto rubrica[], int n);
void eliminaContatto(struct Contatto rubrica[], int *n);
void rimuoviNewline(char *str);

int main() {
    struct Contatto rubrica[MAX_CONTATTI]; // Array di contatti
    int n = 0; // Numero contatti attuali
    int scelta;

    do {
        printf("\n--- Rubrica Telefonica ---\n");
        printf("1. Aggiungi contatto\n");
        printf("2. Visualizza tutti i contatti\n");
        printf("3. Ricerca contatto per cognome\n");
        printf("4. Elimina contatto per cognome\n");
        printf("5. Esci\n");
        printf("Scelta: ");
        scanf("%d", &scelta);
        getchar(); // consuma il '\n' rimasto nel buffer

        switch (scelta) {
            case 1:
                aggiungiContatto(rubrica, &n);
                break;
            case 2:
                visualizzaContatti(rubrica, n);
                break;
            case 3:
                cercaContatto(rubrica, n);
                break;
            case 4:
                eliminaContatto(rubrica, &n);
                break;
            case 5:
                printf("Uscita dal programma.\n");
                break;
            default:
                printf("Scelta non valida.\n");
        }
    } while (scelta != 5);

    return 0;
}

// Rimuove '\n' da una stringa letta con fgets
void rimuoviNewline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

// Aggiungi un contatto
void aggiungiContatto(struct Contatto rubrica[], int *n) {
    if (*n >= MAX_CONTATTI) {
        printf("Rubrica piena! Impossibile aggiungere altri contatti.\n");
        return;
    }

    printf("Inserisci nome: ");
    fgets(rubrica[*n].nome, sizeof(rubrica[*n].nome), stdin);
    rimuoviNewline(rubrica[*n].nome);

    printf("Inserisci cognome: ");
    fgets(rubrica[*n].cognome, sizeof(rubrica[*n].cognome), stdin);
    rimuoviNewline(rubrica[*n].cognome);

    printf("Inserisci telefono: ");
    fgets(rubrica[*n].telefono, sizeof(rubrica[*n].telefono), stdin);
    rimuoviNewline(rubrica[*n].telefono);

    (*n)++;
    printf("Contatto aggiunto con successo!\n");
}

// Visualizza contatti
void visualizzaContatti(struct Contatto rubrica[], int n) {
    if (n == 0) {
        printf("Rubrica vuota.\n");
        return;
    }

    printf("\n--- Elenco Contatti ---\n");
    for (int i = 0; i < n; i++) {
        printf("%d) %s %s - %s\n", i + 1,
               rubrica[i].nome,
               rubrica[i].cognome,
               rubrica[i].telefono);
    }
}

// Cerca contatto per cognome
void cercaContatto(struct Contatto rubrica[], int n) {
    char cognome[30];
    int trovato = 0;

    printf("Inserisci il cognome da cercare: ");
    fgets(cognome, sizeof(cognome), stdin);
    rimuoviNewline(cognome);

    for (int i = 0; i < n; i++) {
        if (strcmp(rubrica[i].cognome, cognome) == 0) {
            printf("Contatto trovato: %s %s - %s\n",
                   rubrica[i].nome,
                   rubrica[i].cognome,
                   rubrica[i].telefono);
            trovato = 1;
        }
    }

    if (!trovato) {
        printf("Nessun contatto trovato con cognome %s.\n", cognome);
    }
}

// Elimina contatto per cognome
void eliminaContatto(struct Contatto rubrica[], int *n) {
    char cognome[30];
    int trovato = -1;

    if (*n == 0) {
        printf("Rubrica vuota, nulla da eliminare.\n");
        return;
    }

    printf("Inserisci il cognome del contatto da eliminare: ");
    fgets(cognome, sizeof(cognome), stdin);
    rimuoviNewline(cognome);

    for (int i = 0; i < *n; i++) {
        if (strcmp(rubrica[i].cognome, cognome) == 0) {
            trovato = i;
            break;
        }
    }

    if (trovato != -1) {
        for (int i = trovato; i < *n - 1; i++) {
            rubrica[i] = rubrica[i + 1];
        }
        (*n)--;
        printf("Contatto eliminato con successo.\n");
    } else {
        printf("Nessun contatto trovato con cognome %s.\n", cognome);
    }
}
