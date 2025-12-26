#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Ogrenci
{
    char ogrID[9];
    char ad[30];
    char soyad[30];
    int puan;
    struct Ogrenci *next;
    struct Ogrenci *prev;
} Ogrenci;

//////////////////////////////////////////////
typedef struct Yazar
{
    int yazarID;
    char yazarAd[30];
    char yazarSoyad[30];
    struct Yazar *next;
} Yazar;
////////////////////////////////////////////////
typedef struct KitapOrnek
{
    char EtiketNo[20];
    char Durum[9];
    struct KitapOrnek *next;
} KitapOrnek;

//////////////////////////////////////////////////
typedef struct Kitap
{
    char kitapAdi[30];
    char ISBN[14];
    int adet;
    struct Kitap *next;
    struct KitapOrnek *head;
} Kitap;
//////////////////////////////////////////////////
typedef struct KitapYazar
{
    char ISBN[14];
    int YazarID;
} KitapYazar;

//////////////////////////////////////

typedef struct Tarih
{
    unsigned int gun : 5;
    unsigned int ay : 4;
    unsigned int yil : 12;
} Tarih;

//////////////////////////////////////

typedef struct KitapOdunc
{
    char EtiketNo[20];
    char ogrID[9];
    unsigned int islemTipi : 1;
    struct Tarih islemTarihi;
} KitapOdunc;

// #\\//#\\//#\\//#\\//#\\//#\\//#\\//#\\//#\\//#\\//#\\//       yazar islemleri
Yazar *Yazar_File_Read();
void Yazar_Listeleme(Yazar *head);
void Yazr_yazarEkle(Yazar *head);
void Yazar_yazarSil(Yazar *head, Yazar *compareNode, int (*fptr)(Yazar *n1, Yazar *n2), KitapYazar **arrOfKitapYazar);
void Yazar_File_Write(Yazar *head);
void Yazar_yazarDuzenle(Yazar *head, Yazar *compareNode, int (*fptr)(Yazar *n1, Yazar *n2));

int Yazar_CompareID(Yazar *n1, Yazar *n2);
int Yazar_CompareAd(Yazar *n1, Yazar *n2); // function pointers for compare Data
int Yazar_CompareSoyad(Yazar *n1, Yazar *n2);

// #\\//#\\//#\\//#\\//#\\//#\\//#\\//#\\//#\\//#\\//#\\//   ogrenci islemleri
Ogrenci *Ogrenci_File_Read();
void Ogrenci_Listeleme(Ogrenci *head);
void Ogrenci_ogrenciEkle(Ogrenci *head);
void Ogrenci_ogrenciSil(Ogrenci *head, Ogrenci *compareNode, int (*fptr)(Ogrenci *n1, Ogrenci *n2));
void Ogrenci_ogrenciDuzenle(Ogrenci *head, Ogrenci *compareNode, int (*fptr)(Ogrenci *n1, Ogrenci *n2));
void Ogrenci_File_Write(Ogrenci *head);

int Ogrenci_CompareID(Ogrenci *n1, Ogrenci *n2);
int Ogrenci_CompareAd(Ogrenci *n1, Ogrenci *n2); // function pointers for compare Data
int Ogrenci_CompareSoyad(Ogrenci *n1, Ogrenci *n2);

// #\\//#\\//#\\//#\\//#\\//#\\//#\\//#\\//#\\//#\\//#\\//           //kitap islemleri
Kitap *Kitap_File_Read();//
void Kitap_Listeleme(Kitap *head);//
void Kitap_insert_sorted(Kitap **head, Kitap *new_book);//

KitapOdunc **KitapOdunc_read_File();//
void Kitap_KitapOdunc_Listeleme(KitapOdunc **arr);//
void KitapOrnek_Read_File(Kitap *curr_data);//

KitapOrnek *Kitap_KitapOrnek_Read_File(Kitap *curr_data, KitapOdunc **arrOfKitapOdunc);//
void Kitap_KitapOrnek_Listeleme(KitapOrnek *);//
KitapYazar **Kitap_KitapYazar_read_File();//
void Kitap_KitapYazar_Listeleme(KitapYazar **arr);//
char *Kitap_OrnekKitap_CheckDurum_fill(char *EtiketNo, KitapOdunc **arrOfKitapOdunc);//
void Kitaplar_AllDetay(Kitap *head);
// #\\//#\\//#\\//#\\//#\\//#\\//#\\//#\\//#\\//#\\//#\\//

int main()
{

    Yazar *Yazar_head = Yazar_File_Read();
    ; // Yazar bilhileri
    int yazarID;
    char yazarAd[30];
    char yazarSoyad[30];
    int (*Yazar_fptr[3])(Yazar *, Yazar *) = {Yazar_CompareID, Yazar_CompareAd, Yazar_CompareSoyad};
    Yazar *Yazar_compareNode = (Yazar *)malloc(sizeof(Yazar));
    ////////////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////////////

    Ogrenci *Ogrenci_head = Ogrenci_File_Read();
    ; // Ogrenci bilgileri
    char ogrID[9];
    char ad[30];
    char soyad[30];

    int (*Ogrenci_fptr[3])(Ogrenci *, Ogrenci *) = {Ogrenci_CompareID, Ogrenci_CompareAd, Ogrenci_CompareSoyad};
    Ogrenci *Ogrenci_compareNode = (Ogrenci *)malloc(sizeof(Ogrenci));

    //////////////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////////////      //kitap islemleri

    KitapOdunc **arrOfKitapOdunc = KitapOdunc_read_File(); // kitap odunc
    Kitap *Kitap_head = Kitap_File_Read(arrOfKitapOdunc);
    ;                                                            // kitap
    KitapYazar **arrOfKitapYazar = Kitap_KitapYazar_read_File(); // kitap yazar

    ///////////////////////////////////////////////////
    ///////////////////////////////////////////////////
    ///////////////////////////////////////////////////
    int mainChoice = 1;
    int subChoice;
    int subChoice2;

    while (mainChoice != 0)
    {
        printf("1-yazar islemleri\n2-ogrenci islemleri\n3-kitap islemleri\n0-Exit\nEnter your chioce : ");
        scanf("%d", &mainChoice);
        switch (mainChoice)
        {
        case 1:

            printf("\n");
            printf("\n");
            printf("\n");
            printf("1-Yazar Ekle\n2-Yazar Sil\n3-Yazar Duzenle\n4-Yazarlari Listeleme\n0-Back to Menu\nEnter your choice :");
            scanf("%d", &subChoice);

            switch (subChoice) // Yazar islemleri
            {
            case 1: // ekle islemi
                Yazr_yazarEkle(Yazar_head);
                Yazar_Listeleme(Yazar_head);
                Yazar_File_Write(Yazar_head);
                break;
            case 2:
                printf("\n1-ID\n2-Ad\n3-Soyad\n");
                printf("\nneye gore silmek istersiniz : ");
                scanf("%d", &subChoice2);

                if (subChoice2 == 1)
                {
                    printf("ID :");
                    scanf("%d", &yazarID);
                    Yazar_compareNode->yazarID = yazarID;
                    Yazar_yazarSil(Yazar_head, Yazar_compareNode, Yazar_fptr[0], arrOfKitapYazar);
                }
                else if (subChoice2 == 2)
                {
                    printf("Ad : ");
                    scanf("%s", yazarAd);
                    strcpy(Yazar_compareNode->yazarAd, yazarAd);
                    Yazar_yazarSil(Yazar_head, Yazar_compareNode, Yazar_fptr[1], arrOfKitapYazar);
                }
                else
                {
                    printf("Soyad : ");
                    scanf("%s", yazarSoyad);
                    strcpy(Yazar_compareNode->yazarSoyad, yazarSoyad);
                    Yazar_yazarSil(Yazar_head, Yazar_compareNode, Yazar_fptr[2], arrOfKitapYazar);
                }
                
                Yazar_Listeleme(Yazar_head);
                Yazar_File_Write(Yazar_head);
                break;

            case 3:

                printf("\n1-ID\n2-Ad\n3-Soyad\n");
                printf("\nneye gore aramak istersiniz : ");
                scanf("%d", &subChoice2);

                if (subChoice2 == 1)
                {
                    printf("ID :");
                    scanf("%d", &yazarID);
                    Yazar_compareNode->yazarID = yazarID;
                    Yazar_yazarDuzenle(Yazar_head, Yazar_compareNode, Yazar_fptr[0]);
                }
                else if (subChoice2 == 2)
                {
                    printf("Ad : ");
                    scanf("%s", yazarAd);
                    strcpy(Yazar_compareNode->yazarAd, yazarAd);
                    Yazar_yazarDuzenle(Yazar_head, Yazar_compareNode, Yazar_fptr[1]);
                }
                else
                {
                    printf("Soyad : ");
                    scanf("%s", yazarSoyad);
                    strcpy(Yazar_compareNode->yazarSoyad, yazarSoyad);
                    Yazar_yazarDuzenle(Yazar_head, Yazar_compareNode, Yazar_fptr[2]);
                }
                Yazar_Listeleme(Yazar_head);
                Yazar_File_Write(Yazar_head);
                break;

            case 4:
                Yazar_Listeleme(Yazar_head);
                break;
            case 0:
                break;
            default:
                break;
            }
            break;
        case 2:

            printf("\n");
            printf("\n");
            printf("\n");
            printf("1-Ogrenci Ekle\n2-Ogrenci Sil\n3-Ogrenci Duzenle\n4-Ogrencileri Listeleme\n0-Back to Menu\nEnter your choice :");
            scanf("%d", &subChoice);
            switch (subChoice)
            {
            case 1:
                Ogrenci_ogrenciEkle(Ogrenci_head);
                Ogrenci_Listeleme(Ogrenci_head);
                Ogrenci_File_Write(Ogrenci_head);
                break;
            case 2:
                printf("\n1-ID\n2-Ad\n3-Soyad\n");
                printf("\nneye gore silmek istersiniz : ");
                scanf("%d", &subChoice2);

                if (subChoice2 == 1)
                {
                    printf("ID :");
                    scanf("%s", ogrID);
                    strcpy(Ogrenci_compareNode->ogrID, ogrID);
                    Ogrenci_ogrenciSil(Ogrenci_head, Ogrenci_compareNode, Ogrenci_fptr[0]);
                }
                else if (subChoice2 == 2)
                {

                    printf("Ad : ");
                    scanf("%s", ad);
                    strcpy(Ogrenci_compareNode->ad, yazarAd);
                    Ogrenci_ogrenciSil(Ogrenci_head, Ogrenci_compareNode, Ogrenci_fptr[1]);
                }
                else
                {
                    printf("Soyad : ");
                    scanf("%s", soyad);
                    strcpy(Ogrenci_compareNode->soyad, soyad);
                    Ogrenci_ogrenciSil(Ogrenci_head, Ogrenci_compareNode, Ogrenci_fptr[2]);
                }
                Ogrenci_Listeleme(Ogrenci_head);
                Ogrenci_File_Write(Ogrenci_head);

                break;
            case 3:
                printf("\n1-ID\n2-Ad\n3-Soyad\n");
                printf("\nneye gore aramak istersiniz : ");
                scanf("%d", &subChoice2);

                if (subChoice2 == 1)
                {
                    printf("ID :");
                    scanf("%s", ogrID);
                    strcpy(Ogrenci_compareNode->ogrID, ogrID);
                    Ogrenci_ogrenciDuzenle(Ogrenci_head, Ogrenci_compareNode, Ogrenci_fptr[0]);
                }
                else if (subChoice2 == 2)
                {
                    printf("Ad : ");
                    scanf("%s", ad);
                    strcpy(Ogrenci_compareNode->ad, ad);
                    Ogrenci_ogrenciDuzenle(Ogrenci_head, Ogrenci_compareNode, Ogrenci_fptr[1]);
                }
                else
                {
                    printf("Soyad : ");
                    scanf("%s", soyad);
                    strcpy(Ogrenci_compareNode->soyad, soyad);
                    Ogrenci_ogrenciDuzenle(Ogrenci_head, Ogrenci_compareNode, Ogrenci_fptr[2]);
                }
                Ogrenci_Listeleme(Ogrenci_head);
                Ogrenci_File_Write(Ogrenci_head);

                break;
            case 4:
                Ogrenci_Listeleme(Ogrenci_head);
                break;
            case 0:
                break;
            default:
                break;
            }

            break;
        case 3:
            printf("\n");
            printf("\n");

            printf("1-kitap odunc listeleme\n2-kitap versyonlari listeleme\n3-kitap ve yazar  listeleme\n4-kitap detaylarini listeleme\n5-All detay listeleme");
            printf("\nEnter your choice : ");
            scanf("%d", &subChoice);

            switch (subChoice)
            {
            case 1:
                Kitap_KitapOdunc_Listeleme(arrOfKitapOdunc);
                break;
            case 2:
                Kitap_KitapOrnek_Listeleme(Kitap_head->head);
                break;
                
            case 3:
                 Kitap_KitapYazar_Listeleme(arrOfKitapYazar);
                break;
            case 4:
                Kitap_Listeleme(Kitap_head);
                break;
            case 5:
                Kitaplar_AllDetay(Kitap_head);
                break;
            case 0:
                break;
            default:
                break;
            }

            break;
        default:
            break;
        }
    }
}

////////////////////////////////////////////////////////////////////
// #########################################################                 kitap fonksyonlari
//////////////////////////////////////////////////////////////////

void Kitaplar_AllDetay(Kitap *head)
{
    while (head != NULL)
    {
        printf("\n---------------------------------------------------------------\n");
        printf("Kitap Adi : %s\n ISBN : %s\nAdet :%d\n", head->kitapAdi, head->ISBN, head->adet);
        printf("kitap versyonlari :\n");

        while (head->head != NULL)
        {
            printf("\tEtiket NO : %s\tDurum : %s\n", head->head->EtiketNo, head->head->Durum);
            head->head = head->head->next;
        }

        head = head->next;
    }
}

//////////////////////////////////////////////////////////////////

void Kitap_KitapYazar_Listeleme(KitapYazar **arr)
{
    int i = 0;
    while (arr[i] != NULL)
    {
        printf("\n------------------------------------------------------------------\n");
        printf("Etiket no :%s\nYazar ID: %d", arr[i]->ISBN, arr[i]->YazarID);

        i++;
    }
}
//////////////////////////////////////////////////////////////////
KitapYazar **Kitap_KitapYazar_read_File()
{
    FILE *fp = fopen("KitapYazar.csv", "r");
    char buf[255];
    int i = 0;

    KitapYazar **ArrayOfKitapYazar = (KitapYazar **)malloc(sizeof(KitapYazar *));
    KitapYazar *head = (KitapYazar *)malloc(sizeof(KitapYazar));

    if (fgets(buf, 255, fp) != NULL)
    {

        sscanf(buf, "%[^,],%d\n", head->ISBN, &(head->YazarID));
    }
    else
    {
        return NULL;
    }

    ArrayOfKitapYazar[i++] = head;

    KitapYazar *curr_data;

    while (fgets(buf, 255, fp) != NULL)
    {

        ArrayOfKitapYazar = (KitapYazar **)realloc(ArrayOfKitapYazar, sizeof(KitapYazar *) * (i + 1));
        curr_data = (KitapYazar *)malloc(sizeof(KitapYazar));

        sscanf(buf, "%[^,],%d\n", curr_data->ISBN, &(curr_data->YazarID));
        ArrayOfKitapYazar[i] = curr_data;
        i++;
    }

    ArrayOfKitapYazar[i] = NULL;

    fclose(fp);
    return ArrayOfKitapYazar;
}

///////////////////////////////////////////////////////////////////

void Kitap_Listeleme(Kitap *head)
{
    while (head != NULL)
    {
        // printf("\nID:%s",head->ogrID);
        printf("Kitap adi : %s\t\tISBN : %s\t\tAdet: %d\n", head->kitapAdi, head->ISBN, head->adet);
        head = head->next;
    }
}

///////////////////////////////////////////////////////////////////

Kitap *Kitap_File_Read(KitapOdunc **arrOfKitapOdunc)
{
    FILE *fp = fopen("Kitaplar.csv", "r");
    char buf[255];

    Kitap *head = (Kitap *)malloc(sizeof(Kitap));

    if (fgets(buf, 255, fp) != NULL)
    {
        sscanf(buf, "%[^,],%[^,],%d\n", head->kitapAdi, head->ISBN, &(head->adet));

        head->head = Kitap_KitapOrnek_Read_File(head, arrOfKitapOdunc);

        head->next = NULL;
    }
    else
    {
        return NULL;
    }

    Kitap *curr_data;
    char kitapAdi[30];
    int ISBN;

    while (fgets(buf, 255, fp) != NULL)
    {
        curr_data = (Kitap *)malloc(sizeof(Kitap));
        sscanf(buf, "%[^,],%[^,],%d\n", curr_data->kitapAdi, curr_data->ISBN, &(curr_data->adet));

        curr_data->head = Kitap_KitapOrnek_Read_File(curr_data, arrOfKitapOdunc);

        Kitap_insert_sorted(&head, curr_data);
    }
    fclose(fp);
    return head;
}

/////////////////////////////////////////////////////////////////////

void Kitap_insert_sorted(Kitap **head, Kitap *new_book)
{

    if (*head == NULL)
    {
        new_book->next = NULL;
        *head = new_book;
        return;
    }

    if (strcmp(new_book->kitapAdi, (*head)->kitapAdi) < 0 || (strcmp(new_book->kitapAdi, (*head)->kitapAdi) == 0 && strcmp(new_book->ISBN, (*head)->ISBN) < 0))
    {
        new_book->next = *head;
        *head = new_book;
        return;
    }
    Kitap *current = *head;

    while (current->next != NULL && (strcmp(new_book->kitapAdi, current->next->kitapAdi) > 0 || (strcmp(new_book->kitapAdi, current->next->kitapAdi) == 0 && strcmp(new_book->ISBN, current->next->ISBN) > 0)))
    {
        current = current->next;
    }
    new_book->next = current->next;
    current->next = new_book;
}
//////////////////////////////////////////////////////////////
KitapOrnek *Kitap_KitapOrnek_Read_File(Kitap *curr_data, KitapOdunc **arrOfKitapOdunc)
{
    // FILE fp=fopen("")

    KitapOrnek *newKitapOrnek;

    char buf[10];
    int i;
    int n = curr_data->adet;
    curr_data->head = (KitapOrnek *)malloc(sizeof(KitapOrnek));
    KitapOrnek *tmp;

    if (n > 0)
    {
        strcpy(curr_data->head->EtiketNo, curr_data->ISBN);
        strcat(curr_data->head->EtiketNo, "_");
        itoa(1, buf, 10);
        strcat(curr_data->head->EtiketNo, buf);

        strcpy(curr_data->head->Durum, Kitap_OrnekKitap_CheckDurum_fill(curr_data->head->EtiketNo, arrOfKitapOdunc));
    }

    tmp = curr_data->head;
    for (i = 1; i < n; i++)
    {

        newKitapOrnek = (KitapOrnek *)malloc(sizeof(KitapOrnek));

        strcpy(newKitapOrnek->EtiketNo, curr_data->ISBN);
        strcat(newKitapOrnek->EtiketNo, "_");
        itoa(i + 1, buf, 10);
        strcat(newKitapOrnek->EtiketNo, buf);

        strcpy(newKitapOrnek->Durum, Kitap_OrnekKitap_CheckDurum_fill(newKitapOrnek->EtiketNo, arrOfKitapOdunc));
        tmp->next = newKitapOrnek;
        tmp = newKitapOrnek;
    }
    tmp->next = NULL;

    return curr_data->head;
}

/////////////////////////////////////////////////////////////

KitapOdunc **KitapOdunc_read_File()
{

    FILE *fp = fopen("KitapOdunc.csv", "r");
    char buf[255];
    int i = 0;

    KitapOdunc **ArrayOfKitapOdunc = (KitapOdunc **)malloc(sizeof(KitapOdunc *));

    KitapOdunc *head = (KitapOdunc *)malloc(sizeof(KitapOdunc));

    unsigned islemTipi, gun, ay, yil;

    if (fgets(buf, 255, fp) != NULL)
    {

        sscanf(buf, "%[^,],%[^,],%u,%u.%u.%u\n", head->EtiketNo, head->ogrID, &islemTipi, &gun, &ay, &yil);

        head->islemTarihi.gun = gun;
        head->islemTarihi.ay = ay;
        head->islemTarihi.yil = yil;
        head->islemTipi = islemTipi;
    }
    else
    {
        return NULL;
    }

    ArrayOfKitapOdunc[i++] = head;

    KitapOdunc *curr_data;

    while (fgets(buf, 255, fp) != NULL)
    {

        ArrayOfKitapOdunc = (KitapOdunc **)realloc(ArrayOfKitapOdunc, sizeof(KitapOdunc *) * (i + 1));
        curr_data = (KitapOdunc *)malloc(sizeof(KitapOdunc));

        sscanf(buf, "%[^,],%[^,],%u,%u.%u.%u\n", curr_data->EtiketNo, curr_data->ogrID, &islemTipi, &gun, &ay, &yil);
        curr_data->islemTarihi.gun = gun;
        curr_data->islemTarihi.ay = ay;
        curr_data->islemTarihi.yil = yil;
        curr_data->islemTipi = islemTipi;

        ArrayOfKitapOdunc[i] = curr_data;
        i++;
    }

    ArrayOfKitapOdunc[i] = NULL;

    fclose(fp);
    return ArrayOfKitapOdunc;
}
/////////////////////////////////////////////////////////////

void Kitap_KitapOdunc_Listeleme(KitapOdunc **arr)
{
    int i = 0;
    while (arr[i] != NULL)
    {
        printf("\n------------------------------------------------------------------\n");
        printf("Etiket no :%s\nOgrenci No :%s\n Islem tipi :%u\n Tarih :%u/%u/%u\n", arr[i]->EtiketNo, arr[i]->ogrID, arr[i]->islemTipi, arr[i]->islemTarihi.gun, arr[i]->islemTarihi.ay, arr[i]->islemTarihi.yil);
        printf("\n------------------------------------------------------------------\n");
        i++;
    }
}
/////////////////////////////////////////////////////////////

void Kitap_KitapOrnek_Listeleme(KitapOrnek *head)
{
    while (head != NULL)
    {
        printf("\n%s", head->EtiketNo);
        head = head->next;
    }
}
/////////////////////////////////////////////////////////////
char *Kitap_OrnekKitap_CheckDurum_fill(char *EtiketNo, KitapOdunc **arrOfKitapOdunc)
{
    int i = 0;

    while (arrOfKitapOdunc[i] != NULL)
    {
        if (!strcmp(EtiketNo, arrOfKitapOdunc[i]->EtiketNo))
        {

            return arrOfKitapOdunc[i]->ogrID;
        }
        i++;
    }

    return "Rafta";
}

////////////////////////////////////////////////////////////////////
// #########################################################                 ogrenci fonksyonlari
///////////////////////////////////////////////////////////////////

int Ogrenci_CompareID(Ogrenci *n1, Ogrenci *n2)
{
    return strcmp(n1->ogrID, n2->ogrID);
}
int Ogrenci_CompareAd(Ogrenci *n1, Ogrenci *n2)
{
    return strcmp(n1->ad, n2->ad);
}
int Ogrenci_CompareSoyad(Ogrenci *n1, Ogrenci *n2)
{
    return strcmp(n1->soyad, n2->soyad);
}
////////////////////////////////////////////////////////////////////////////////////////
void Ogrenci_Listeleme(Ogrenci *head)
{

    while (head != NULL)
    {
        // printf("\nID:%s",head->ogrID);
        printf("yazar id : %s\tyazar Ad : %s\t yazar Soyad: %s\tpuan: %d\n", head->ogrID, head->ad, head->soyad, head->puan);
        head = head->next;
    }
}

//////////////////////////////////////////////////////////////////////////////////////////////
Ogrenci *Ogrenci_File_Read()
{
    FILE *fp = fopen("Ogrenciler.csv", "r");
    char buf[255];

    Ogrenci *head = (Ogrenci *)malloc(sizeof(Ogrenci));
    head->prev = NULL;

    if (fgets(buf, 255, fp) != NULL)
    {

        sscanf(buf, "%[^,],%[^,],%[^,],%d\n", head->ogrID, head->ad, head->soyad, &(head->puan));
    }
    else
    {

        return NULL;
    }

    Ogrenci *prev_data = head, *curr_data;

    while (fgets(buf, 255, fp) != NULL)
    {

        curr_data = (Ogrenci *)malloc(sizeof(Ogrenci));
        prev_data->next = curr_data;
        sscanf(buf, "%[^,],%[^,],%[^,],%d\n", curr_data->ogrID, curr_data->ad, curr_data->soyad, &(curr_data->puan));
        curr_data->prev = prev_data;
        prev_data = curr_data;
    }
    prev_data->next = NULL;
    fclose(fp);
    return head;
}

/////////////////////////////////////////////////////////////////////////////////////
void Ogrenci_ogrenciEkle(Ogrenci *head)
{
    Ogrenci *newNode = (Ogrenci *)malloc(sizeof(Ogrenci));
    Ogrenci *tmp = head;

    char ogrID[9];
    char ad[30];
    char soyad[30];
    int puan;

    printf("\n Ogrenci ID : ");
    scanf("%s", ogrID);

    printf("\n Ogrenci adi : ");
    scanf("%s", ad);

    printf("\n Ogrenci soyadi : ");
    scanf("%s", soyad);

    while (tmp->next != NULL)
    {
        tmp = tmp->next;
    }

    strcpy(newNode->ogrID, ogrID);
    strcpy(newNode->ad, ad);
    strcpy(newNode->soyad, soyad);
    newNode->puan = 100;

    tmp->next = newNode;
    newNode->prev = tmp;
    newNode->next = NULL;
}
/////////////////////////////////////////////////////////////////////////////////
void Ogrenci_ogrenciSil(Ogrenci *head, Ogrenci *compareNode, int (*fptr)(Ogrenci *n1, Ogrenci *n2))
{
    Ogrenci *temp = head, *prev;

    if (temp != NULL && (*fptr)(head, compareNode) == 0)
    {
        head = temp->next;
        head->prev = NULL;
        free(temp);
        return;
    }

    while (temp != NULL && fptr(temp, compareNode) != 0)
    {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL)
    {
        printf("\nbulunmadi!\n");
        return;
    }
    prev->next = temp->next;

    if (prev->next != NULL)
    {
        prev->next->prev = prev;
    }

    free(temp);
    printf("\nsilindi\n");
}
/////////////////////////////////////////////////////////////////////////////////
void Ogrenci_ogrenciDuzenle(Ogrenci *head, Ogrenci *compareNode, int (*fptr)(Ogrenci *n1, Ogrenci *n2))
{

    char ogrID[9];
    char ad[30];
    char soyad[30];
    int puan;

    if (head != NULL && (*fptr)(head, compareNode) == 0)
    {
        printf("\nbulundu!\n");

        printf("yy");
        printf("\nyeni ogenci ID : ");
        scanf("%s", ogrID);

        printf("yeni adi giriniz : ");
        scanf("%s", ad);

        printf("yeni soyadini giriniz : ");
        scanf("%s", soyad);

        printf("yeni puan : ");
        scanf("%d", &puan);

        strcpy(head->ogrID, ogrID);
        strcpy(head->ad, ad);
        strcpy(head->soyad, soyad);
        head->puan = puan;

        printf("\nduzenlendi\n");

        return;
    }

    while (head != NULL && fptr(head, compareNode) != 0)
    {
        head = head->next;
    }

    if (head == NULL)
    {
        printf("\nbulunmadi!\n");
        return;
    }

    printf("\nyeni ogenci ID : ");
    scanf("%s", ogrID);

    printf("yeni adi giriniz : ");
    scanf("%s", ad);

    printf("yeni soyadini giriniz : ");
    scanf("%s", soyad);

    printf("yeni puan : ");
    scanf("%d", &puan);

    strcpy(head->ogrID, ogrID);
    strcpy(head->ad, ad);
    strcpy(head->soyad, soyad);
    head->puan = puan;
    printf("\nduzenlendi\n");
}
/////////////////////////////////////////////////////////////////////////////////
void Ogrenci_File_Write(Ogrenci *head)
{
    FILE *fp = fopen("Ogrenciler.csv", "w");

    while (head != NULL)
    {

        fprintf(fp, "%s,%s,%s,%d\n", head->ogrID, head->ad, head->soyad, head->puan);
        head = head->next;
    }
    fclose(fp);
    return;
}

////////////////////////////////////////////////////////////////////
// #########################################################                 yazar fonksyonlari
///////////////////////////////////////////////////////////////////

int Yazar_CompareID(Yazar *n1, Yazar *n2)
{
    return !((n1->yazarID) == (n2->yazarID));
}
int Yazar_CompareAd(Yazar *n1, Yazar *n2)
{
    return strcmp(n1->yazarAd, n2->yazarAd);
}
int Yazar_CompareSoyad(Yazar *n1, Yazar *n2)
{
    return strcmp(n1->yazarSoyad, n2->yazarSoyad);
}

//////////////////////////////////////////////////

void Yazar_Listeleme(Yazar *head)
{

    while (head != NULL)
    {
        printf("yazar id : %d\t\tyazar Ad : %s\t\t yazar Soyad:%s\n", head->yazarID, head->yazarAd, head->yazarSoyad);
        head = head->next;
    }
}

/////////////////////////////////////////////////////////

Yazar *Yazar_File_Read()
{
    FILE *fp = fopen("Yazarlar.csv", "r");
    char buf[255];

    Yazar *head = (Yazar *)malloc(sizeof(Yazar));
    Yazar *curr_data;
    Yazar *prev_data;

    if (fgets(buf, 255, fp) != NULL)
    {

        sscanf(buf, "%d,%[^,],%[^,\n]", &(head->yazarID), head->yazarAd, head->yazarSoyad);
    }
    else
    {
        return NULL;
    }
    prev_data = head;
    while (fgets(buf, 255, fp) != NULL)
    {

        curr_data = (Yazar *)malloc(sizeof(Yazar));
        prev_data->next = curr_data;
        sscanf(buf, "%d,%[^,],%[^,\n]", &(curr_data->yazarID), curr_data->yazarAd, curr_data->yazarSoyad);
        prev_data = curr_data;
    }
    prev_data->next = NULL;
    fclose(fp);
    return head;
}

////////////////////////////////////////////

void Yazr_yazarEkle(Yazar *head)
{
    Yazar *newNode = (Yazar *)malloc(sizeof(Yazar));
    Yazar *tmp = head;

    int yazarID;
    char yazarAd[30];
    char yazarSoyad[30];

    printf("\n yazar adi : ");
    scanf("%s", yazarAd);

    printf("\n yazar soyadi : ");
    scanf("%s", yazarSoyad);

    while (tmp->next != NULL)
    {
        tmp = tmp->next;
    }

    newNode->yazarID = (tmp->yazarID + 1);
    strcpy(newNode->yazarAd, yazarAd);
    strcpy(newNode->yazarSoyad, yazarSoyad);

    tmp->next = newNode;
    newNode->next = NULL;
}

//////////////////////////////////////////////////////

void Yazar_yazarSil(Yazar *head, Yazar *compareNode, int (*fptr)(Yazar *n1, Yazar *n2), KitapYazar **arrOfKitapYazar)
{

    Yazar *temp = head, *prev;
    int i = 0;

    if (temp != NULL && (*fptr)(head, compareNode) == 0)
    {
        head = temp->next;

        while (arrOfKitapYazar[i] != NULL)
        {
            if (temp->yazarID == arrOfKitapYazar[i]->YazarID)
            { // kitap ile yazar iliski
                arrOfKitapYazar[i]->YazarID = -1;
            }
            i++;
        }
        free(temp);
        return;
    }

    while (temp != NULL && fptr(temp, compareNode) != 0)
    {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL)
    {
        printf("\nbulunmadi!\n");
        return;
    }
    prev->next = temp->next;

    i = 0;
    while (arrOfKitapYazar[i] != NULL)
    {
        if (temp->yazarID == arrOfKitapYazar[i]->YazarID)
        { // kitap ile yazar iliski
            arrOfKitapYazar[i]->YazarID = -1;
        }
        i++;
    }

    free(temp);
    printf("\nsilindi\n");
}

////////////////////////////////////////////////////
void Yazar_File_Write(Yazar *head)
{
    FILE *fp = fopen("Yazarlar.csv", "w");

    while (head != NULL)
    {

        fprintf(fp, "%d,%s,%s\n", head->yazarID, head->yazarAd, head->yazarSoyad);
        head = head->next;
    }
    fclose(fp);
    return;
}
/////////////////////////////////////////////////////////

void Yazar_yazarDuzenle(Yazar *head, Yazar *compareNode, int (*fptr)(Yazar *n1, Yazar *n2))
{

    char yazarAd[30];
    char yazarSoyad[30];

    if (head != NULL && (*fptr)(head, compareNode) == 0)
    {
        printf("\nbulundu!\n");

        printf("yeni adi giriniz : ");
        scanf("%s", yazarAd);

        printf("yeni soyadini giriniz : ");
        scanf("%s", yazarSoyad);

        strcpy(head->yazarAd, yazarAd);
        strcpy(head->yazarSoyad, yazarSoyad);

        printf("\nduzenlendi\n");

        return;
    }

    while (head != NULL && fptr(head, compareNode) != 0)
    {
        head = head->next;
    }
    if (head == NULL)
    {
        printf("\nbulunmadi!\n");
        return;
    }

    printf("yeni adi giriniz : ");
    scanf("%s", yazarAd);

    printf("yeni soyadini giriniz : ");
    scanf("%s", yazarSoyad);
    strcpy(head->yazarAd, yazarAd);
    strcpy(head->yazarSoyad, yazarSoyad);
    printf("\nduzenlendi\n");
}
