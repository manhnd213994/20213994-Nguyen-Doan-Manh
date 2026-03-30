#include <stdio.h>
#include <stdlib.h>
/*define student name struct */
typedef struct {
	char firstname[50];
	char lastname[50];
	int age;
} Student;
/* Cấu trúc của hàm so sánh cho qsort luôn có dạng:
	int compare(const void *a, const void *b)
	Sử dụng strcmp() để so sánh chuỗi. */
/* So sánh First name */
int compare_firstname(const void *pa, const void *pb)
{
	const Student *s1 = (const Student *)pa;
	const Student *s2 = (const Student *)pb;
	return strcmp(s1->firstname, s2->firstname);
}
/* So sánh Last name */
int compare_lastname(const void *pa, const void *pb)
{
	const Student *s1 = (const Student *)pa;
	const Student *s2 = (const Student *)pb;
	return strcmp(s1->lastname, s2->lastname);
}
/* Hàm kiểm tra tuổi, chỉ in nếu tuổi > 20 */
void isolder(Student *s) 
{
	if (s->age > 20) 
	{
		printf("%s %s, %d\n", s->firstname, s->lastname, s->age);
	}
}
/* Duyệt qua toàn bộ mảng */
void apply(Student *arr, int n, void (*fp)(Student *)) 
{
	int i;
	for (i = 0; i < n; i++) 
	{
		fp(&arr[i]);
	}
}
/* In toàn bộ danh sách */
void print_all(Student *arr, int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%-10s %-10s | %d\n", arr[i].firstname, arr[i].lastname, arr[i].age);
    }
    printf("-----------------------------------\n");
}
int main() {
    /* Khởi tạo mảng dữ liệu mẫu */
    Student list[] = {
        {"A", "Nguyen", 19},
        {"B", "Tran", 22},
        {"C", "Le", 21},
        {"D", "Pham", 18},
        {"E", "Hoang", 25}
    };
    int n = sizeof(list) / sizeof(list[0]);

    /* Sắp xếp theo First Name */
    printf("Sap xep theo First Name:\n");
    qsort(records, n, sizeof(Student), compare_firstname);
    print_all(records, n);

    /* Sắp xếp theo Last Name */
    printf("Sap xep theo Last Name:\n");
    qsort(records, n, sizeof(Student), compare_lastname);
    print_all(records, n);

    /*Dung ham apply de loc sinh vien > 20 tuoi */
    printf("Cac sinh vien co tuoi > 20:\n");
    apply(records, n, isolder);
	print_all(records, n);
    return 0;
}
	