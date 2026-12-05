#include<stdio.h>
int absValue(int x);
char cellAt(int row, int col, int n);
void printDiamondRow(int row, int n, int k);

int main(){
	int n, k;
	do{
		printf("Enter size n (odd, 5-21): ");
		scanf("%d", &n);
	}while(n < 5 || n > 21 || n % 2 == 0);

	do{
		printf("Enter number of diamonds k (1-4): ");
		scanf("%d", &k);
	}while(k < 1 || k > 4);

	for(int row = 0; row < n; row++){
		printDiamondRow(row, n, k);
	}
	return 0;
}

int absValue(int x){
	if(x < 0){
		return -x;
	}
	return x;
}

char cellAt(int row, int col, int n){
	int c = n / 2;
	int dist = absValue(row - c) + absValue(col - c);
	if(dist == c){
		int level;
		if(row < n - 1 - row){
			level = row;
		} else{
			level = n - 1 - row;
		}
		return (char)('0' + ((level + 1) % 10));
	}
	if(dist < c){
		if(row == c || col == c){
			return '+';
		}
	}
	return ' ';
}

void printDiamondRow(int row, int n, int k){
	int c = n / 2;
	int rightBorder = c + (c - absValue(row - c));

	for(int d = 0; d < k; d++){
		int endCol;
		if(d < k - 1){
			endCol = n - 1;
		} else{
			endCol = rightBorder;
		}

		for(int col = 0; col <= endCol; col++){
			printf("%c", cellAt(row, col, n));
		}

		if(d < k - 1){
			printf(" ");
		}
	}
	printf("\n");
}
