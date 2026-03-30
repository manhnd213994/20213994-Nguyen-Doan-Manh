#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASHSIZE 101

/* Định nghĩa Node  */
struct nlist {
    struct nlist *next; /* con trỏ đến node tiếp theo trong chain */
    char *name;         /* từ (key) */
    int count;          /* số lần xuất hiện (value) */
};

/*Hash table */
static struct nlist *hashtab[HASHSIZE];

/* Hàm băm: biến chuỗi thành chỉ số mảng */
unsigned hash(char *s) 
{
    unsigned hashval;
    for (hashval = 0; *s != '\0'; s++)
        hashval = *s + 31 * hashval;
    return hashval % HASHSIZE;
}

/* Hàm sao chép chuỗi */
char *my_strdup(char *s) 
{
    char *p;
    p = (char *) malloc(strlen(s) + 1);
    if (p != NULL)
        strcpy(p, s);
    return p;
}

/* Hàm lookup()
   Tìm từ s trong bảng băm. Nếu thấy trả về con trỏ, 
   nếu không thấy thì tạo mới và chèn vào bảng. */
struct nlist *lookup(char *s) 
{
    struct nlist *np;
    unsigned hashval = hash(s);

    /* Duyệt danh sách liên kết tại vị trí hashval */
    for (np = hashtab[hashval]; np != NULL; np = np->next) 
	{
        if (strcmp(s, np->name) == 0)
            return np; /* Tìm thấy */
    }

    /* Nếu không thấy, tạo bản ghi mới (mặc định cho đề bài 6.2) */
    np = (struct nlist *) malloc(sizeof(*np));
    if (np == NULL || (np->name = my_strdup(s)) == NULL)
        return NULL;
    
    np->count = 0;
    /* Chèn vào đầu danh sách liên kết */
    np->next = hashtab[hashval];
    hashtab[hashval] = np;
    
    return np;
}

/* Hàm cleartable()
   Giải phóng toàn bộ bộ nhớ đã malloc */
void cleartable() 
{
    struct nlist *np, *next_node;
    int i;

    for (i = 0; i < HASHSIZE; i++) 
	{
        np = hashtab[i];
        while (np != NULL) 
		{
            next_node = np->next; /* Lưu lại node tiếp theo trước khi free */
            free(np->name);       /* Free chuỗi tên */
            free(np);             /* Free chính node đó */
            np = next_node;
        }
        hashtab[i] = NULL; /* Đưa con trỏ mảng về NULL cho an toàn */
    }
    printf("\n[Thông báo] Da giai phong toan bo bo nho bang bam.\n");
}

/* Đọc file book.txt và đếm từ */
int main() {
    FILE *fp = fopen("book.txt", "r");
    char word[100];
    struct nlist *result;

    if (fp == NULL) 
	{
        printf("Khong the mo file book.txt\n");
        return 1;
    }

    /* Đọc từng từ trong file */
    while (fscanf(fp, "%99s", word) != EOF) 
	{
        result = lookup(word);
        if (result != NULL) 
		{
            result->count++;
        }
    }
    fclose(fp);

    /* In kết quả tần suất xuất hiện */
    printf("%-15s | %s\n", "Tu vung", "Tan suat");
    for (int i = 0; i < HASHSIZE; i++) 
	{
        for (struct nlist *np = hashtab[i]; np != NULL; np = np->next) 
		{
            printf("%-15s | %d\n", np->name, np->count);
        }
    }

    cleartable();

    return 0;
}