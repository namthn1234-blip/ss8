#include<stdio.h>

countValue(int *arr, int n, int x) {
	int count = 0;
	for(int i = 1; i < n; i++){
		if(*(arr + i) = x){
			count++;
		}
	}
	return count;
}
int main(){
	int n;
	printf("nhap do dai mang: ");
	scanf("%d",&n);
	
	int arr[n];
	for(int i = 0;i< n;i++){
		printf("nhap phan tu thu arr[%d]: ",i);
		scanf("%d",&arr[i]);
	}
	int x;
	printf("nhap gia tri can tim: ");
	scanf("%d",&x);
	
	int result = countValue(arr, n, x);

    printf("So lan xuat hien cua %d la: %d\n", x, result);
	return 0;
}
