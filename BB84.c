#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <time.h>

#define MAX 20

void polarizzatore(char *s, char *output, char *c)
{
    int extra,ch;
    char base;
    for (int i = 0; i < 10; i++)
    {
        printf(" Alice scegli la base per il bit %d(+ rettilinea, X diagonale):", i + 1);
        if (scanf(" %c", &base) != 1)
        {
            printf("\nInput terminato, esco.\n");
            exit(EXIT_FAILURE);
        }
        extra = 0;
        // Controlla se ci sono altri caratteri nella riga
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            extra = 1;
        }
        if ((base != '+' && base != 'X')|| extra)
        {
            printf("base non valida, riprova\n");
            i--;
            continue;
        }
        if (base == '+')
        {
            c[i] = '+';
            if (s[i] == '0')
            {
                output[i] = '|';
            }
            else
            {
                output[i] = '-';
            }
        }
        else
        {
            if (base == 'X')
            {
                c[i] = 'X';
                if (s[i] == '0')
                {
                    output[i] = '/';
                }
                else
                {
                    output[i] = '\\';
                }
            }
        }
    }
    output[10] = '\0';
    c[10] = '\0';
    return;
}

void misura(char *s, char *output, char *output_base, char *bit)
{
    int extra = 0,ch;
    char base;
    for (int i = 0; i < 10; i++)
    {
        printf("  scegli la base per il bit %d(+ rettilinea, X diagonale):", i + 1);
        if(scanf(" %c", &base) != 1)
        {
            printf("\nInput terminato, esco.\n");
            exit(EXIT_FAILURE);
        }
        extra = 0;
        // Controlla se ci sono altri caratteri nella riga
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            extra = 1;
        }
        if ((base != '+' && base != 'X') || extra)
        {
            printf("base non valida, riprova\n");
            i--;
            continue;
        }
        if (base == '+')
        {
            output_base[i] = '+'; // base rettilinea |=0 -=1
            if (s[i] == '|' || s[i] == '-')
            {
                output[i] = s[i];
                
            }
            else
            {
                output[i] = (rand() % 2 == 0) ? '|' : '-'; // base diversa: esito casuale
            }
            bit[i] = (output[i]== '|') ? '0' : '1'; // assegna il bit corretto
        }
        else
        {
            if (base == 'X')
            {
                output_base[i] = 'X';
                if (s[i] == '/' || s[i] == '\\')
                {
                    output[i] = s[i];
                }
                else
                {
                    output[i] = (rand() % 2 == 0) ? '/' : '\\';
                }
                bit[i] = (output[i] == '/') ? '0' : '1'; // assegna il bit corretto
            }
        }
    }
    output[10] = '\0';
    output_base[10] = '\0';
    return;
}
void confronta_basi(char *alice, char *bob, char *output)
{
    for (int i = 0; i < 10; i++)
    {
        if (alice[i] == bob[i])
        {
            output[i] = 'T';
        }
        else
        {
            output[i] = 'F';
        }
    }
    output[10] = '\0';
    return;
}
void elimina_basi_errate(char *s, char *basi_corrette, char *output)
{
    int j = strlen(output);
    for (int i = 0; i < 10; i++)
    {
        if (basi_corrette[i] == 'T')
        {
            if (j >= MAX)
            {
                printf("hai raggiunto la lunghezza massima della chiave\n");
                return;
            }
            output[j] = s[i] == '0' ? '0' : '1'; // assegna il bit corretto
            j++;
        }
        else
        {
            continue;
        }
    }
    output[j] = '\0';
    return;
}
void controlla_MITM(char *alice, char *bob, char *output)
{
    int errors = 0, length = strlen(alice);
    int sample_size = length / 3, posizioni[MAX];
    int selezionate[MAX] = {0};
    if (sample_size == 0)
    {
        printf("\nImpossibile calcolare il QBER: campione insufficiente\n");

        *output = '2'; // Indica che non è possibile calcolare il QBER
        return;
    }
    for (int i = 0; i < length; i++)
    {
        posizioni[i] = i;
    }
    for (int i = 0; i < sample_size; i++)
    {
        // Estrae una posizione tra quelle non ancora utilizzate
        int r = i + rand() % (length - i);

        // Scambia le posizioni
        int temp = posizioni[i];
        posizioni[i] = posizioni[r];
        posizioni[r] = temp;

        // Controlla il bit estratto
        int pos = posizioni[i];
        selezionate[pos] = 1;
        if (alice[pos] != bob[pos])
        {
            errors++;
        }
    }
    int j = 0;
    //serve per eliminare i bit selezionati dal campione e mantenere solo quelli non selezionati
    for (int i = 0; i < length; i++)
    {
        if (selezionate[i] == 0)
        {
            alice[j] = alice[i];
            bob[j] = bob[i];
            j++;
        }
    }

    alice[j] = '\0';
    bob[j] = '\0';
    double qber = (double)errors / sample_size; // Quantum Bit error Rate
    if (qber > 0.20)
    {
        printf("\nEve ha intercettato la chiave! QBER: %.2f\n", qber);
        *output = '1'; // Indica che la chiave non è sicura
        
    }
    else
    {
        printf("\nChiave sicura. QBER: %.2f\n", qber);
        *output = '0'; // Indica che la chiave è sicura
    }
}
void reset(char *s)
{
    memset(s, 0, MAX + 1);
}

int main(void)
{
    int i;
    int ch,extra;//per consumare il buffer di input
    char stringa[11], str_pol[11], str_pol_eve[11], str_pol_bob[11], basi_eve[11], basi_bob[11], basi_alice[11], basi_corrette[11];
    char chiave_alice[MAX + 1] = "";
    char chiave_bob[MAX + 1] = "";
    char blocco_alice[MAX + 1] = "",blocco_bob[MAX + 1] = "";//servono come contenitori per fare il controllo del MITM
    char bit_eve[11], bit_bob[11];
    char scelta, intercettata;
    srand((unsigned)time(NULL));
    printf("premi S per vedere il protocollo con anche Eve, altrimenti premi un qualsiasi altro tasto:");
    if (scanf("%c", &scelta) != 1)
    {
        return EXIT_FAILURE;
    }
    if (scelta == 'S' || scelta == 's')
    {
        do
        {
            printf("-----ALICE-----\n");
            // con Eve
            for (i = 0; i < 10; i++)
            {
                printf("Bit %d: ", i + 1);
                if (scanf(" %c", &stringa[i]) != 1)
                {
                    printf("\nInput terminato, esco.\n");
                    exit(EXIT_FAILURE);
                }
                extra = 0;
                // Controlla se ci sono altri caratteri nella riga
                while ((ch = getchar()) != '\n' && ch != EOF)
                {
                    extra = 1;
                }
                if ((stringa[i] != '0' && stringa[i] != '1') || extra)
                {
                    printf("bit non valido, riprova\n");
                    i--;
                    continue;
                }
            }
            stringa[10] = '\0';
            polarizzatore(stringa, str_pol,basi_alice);
            printf("-----EVE-----\n");
            printf("premi un tasto per continuare:\n");
            _getch();
            misura(str_pol, str_pol_eve, basi_eve, bit_eve);
            printf("-----BOB-----\n");
            printf("premi un tasto per continuare:\n");
            _getch();
            misura(str_pol_eve, str_pol_bob, basi_bob, bit_bob);
            for (i = 0; i < 10; i++)
            {
                printf("nella posizione %d Bob ha usato la base %c\n", i + 1, basi_bob[i]);
            }
            printf("-----ALICE-----\n");
            confronta_basi(basi_alice, basi_bob, basi_corrette);    
            printf(" %s", basi_corrette);
            printf("\n");
            elimina_basi_errate(stringa, basi_corrette, blocco_alice);
            elimina_basi_errate(bit_bob, basi_corrette, blocco_bob);
            /*printf(" %s", chiave_alice);
            printf("\n");
            printf(" %s", chiave_bob);*/
            
            controlla_MITM(blocco_alice, blocco_bob, &intercettata);
            if (intercettata == '1')
            {
                printf("Chiave non sicura, abortire la comunicazione\n");
                printf("Chiave Alice compromessa: %s\n", chiave_alice);
                printf("Chiave  Bob compromessa: %s\n", chiave_bob);
                reset(chiave_alice);
                reset(chiave_bob);
                break;
            }
            if (intercettata == '0')
            {
                /* aggiunge i bit rimasti, senza superare MAX */
                strncat(chiave_alice, blocco_alice, MAX - strlen(chiave_alice));
                strncat(chiave_bob, blocco_bob, MAX - strlen(chiave_bob));
                reset(blocco_alice);
                reset(blocco_bob);
            }
        } while (strlen(chiave_alice) < MAX && strlen(chiave_bob) < MAX);
        if(intercettata != '1')
        {
            printf("Chiave finale Alice: %s\n", chiave_alice);
            printf("Chiave finale Bob: %s\n", chiave_bob);
        }
    }
    else
    {
        do
        {
            // senza Eve
            printf("-----ALICE-----\n");
            for (i = 0; i < 10; i++)
            {
                    printf("Bit %d: ", i + 1);
                    if (scanf(" %c", &stringa[i]) != 1)
                    {
                        printf("\nInput terminato, esco.\n");
                        exit(EXIT_FAILURE);
                    }
                    extra = 0;
                    // Controlla se ci sono altri caratteri nella riga
                    while ((ch = getchar()) != '\n' && ch != EOF)
                    {
                        extra = 1;
                    }
                    if ((stringa[i] != '0' && stringa[i] != '1') || extra)
                    {
                        printf("bit non valido, riprova\n");
                        i--;
                        continue;
                    }
            }
            stringa[10] = '\0';
            polarizzatore(stringa, str_pol, basi_alice);
            printf("-----BOB-----\n");
            printf("premi un tasto per continuare:\n");
            _getch();
            misura(str_pol, str_pol_bob, basi_bob, bit_bob);
            for (i = 0; i < 10; i++)
            {
                printf("nella posizione %d Bob ha usato la base %c\n", i + 1, basi_bob[i]);
            }
            printf("-----ALICE-----\n");
            confronta_basi(basi_alice, basi_bob, basi_corrette);
            printf("%s", basi_corrette);
            printf("\n");
            elimina_basi_errate(stringa, basi_corrette, blocco_alice);
            elimina_basi_errate(bit_bob, basi_corrette, blocco_bob);
           /* printf("%s", chiave_alice);
            printf("\n");
            printf("%s", chiave_bob);
            printf("\n");*/
            controlla_MITM(blocco_alice, blocco_bob,&intercettata);
            if (intercettata == '1')
            {
                printf("Chiave non sicura, abortire la comunicazione\n");
                printf("Chiave Alice compromessa: %s\n", chiave_alice);
                printf("Chiave  Bob compromessa: %s\n", chiave_bob);
                reset(chiave_alice);
                reset(chiave_bob);
            }
            if (intercettata == '0')
            {
                /* aggiunge i bit rimasti, senza superare MAX */
                strncat(chiave_alice, blocco_alice, MAX - strlen(chiave_alice));
                strncat(chiave_bob, blocco_bob, MAX - strlen(chiave_bob));
                reset(blocco_alice);
                reset(blocco_bob);
            }
        } while (strlen(chiave_alice) < MAX && strlen(chiave_bob) < MAX);
        printf("Chiave finale Alice: %s\n", chiave_alice);
        printf("Chiave finale Bob: %s\n", chiave_bob);
    }
}
