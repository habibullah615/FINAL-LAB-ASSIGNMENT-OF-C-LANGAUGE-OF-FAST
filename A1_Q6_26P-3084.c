#include<stdio.h>
int toBase(int n, int base);
int reverseNumber(int n);
int isPalindrome(int n);
void bestBase(int limit, int *base, int *count);

int main(){
	int n, b;
	do{
		printf("Enter n (1-1000) and base (2-9): ");
		scanf("%d %d", &n, &b);
	}while(n < 1 || n > 1000 || b < 2 || b > 9);

	int converted = toBase(n, b);
	if(isPalindrome(converted) == 1){
		printf("%d in base %d = %d (palindrome)\n", n, b, converted);
	} else{
		printf("%d in base %d = %d (not a palindrome)\n", n, b, converted);
	}

	int limit;
	do{
		printf("Enter limit N (1-1000): ");
		scanf("%d", &limit);
	}while(limit < 1 || limit > 1000);

	printf("Palindromes in both base 10 and base 2:\n");
	int dualCount = 0;
	for(int i = 1; i <= limit; i++){
		if(isPalindrome(i) == 1){
			int bin = toBase(i, 2);
			if(isPalindrome(bin) == 1){
				printf("%d = %d\n", i, bin);
				dualCount++;
			}
		}
	}
	printf("Count: %d\n", dualCount);

	int topBase, topCount;
	bestBase(limit, &topBase, &topCount);
	printf("Base with the most palindromes in 1-%d: %d (%d palindromes)\n", limit, topBase, topCount);

	return 0;
}

// Even numbers end with 0 in binary, so reversing drops the leading 0 and it cannot be a palindrome.
// Also 1000 in binary is 1111101000 (10 digits), which easily fits inside the int limit.
int toBase(int n, int base){
	int ans = 0, place = 1;
	while(n > 0){
		int rem = n % base;
		ans = ans + rem * place;
		place = place * 10;
		n = n / base;
	}
	return ans;
}

int reverseNumber(int n){
	int rev = 0;
	while(n > 0){
		rev = rev * 10 + (n % 10);
		n = n / 10;
	}
	return rev;
}

int isPalindrome(int n){
	if(n == reverseNumber(n)){
		return 1;
	}
	return 0;
}

void bestBase(int limit, int *base, int *count){
	*base = 2;
	*count = 0;
	for(int b = 2; b <= 9; b++){
		int c = 0;
		for(int i = 1; i <= limit; i++){
			if(isPalindrome(toBase(i, b)) == 1){
				c++;
			}
		}
		if(c > *count){
			*count = c;
			*base = b;
		}
	}
}
