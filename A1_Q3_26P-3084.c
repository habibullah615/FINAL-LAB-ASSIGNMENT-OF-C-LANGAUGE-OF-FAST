#include<stdio.h>
int gcd(int a, int b);
void normalize(int *num, int *den);
int readFraction(int *num, int *den);
int operate(char op, int n1, int d1, int n2, int d2, int *rn, int *rd);
int compare(int n1, int d1, int n2, int d2);
void printMixed(int num, int den);

int main(){
	int choice, n1, d1, n2, d2, rn, rd;
	do{
		printf("----- FRACTION CALCULATOR -----\n");
		printf("1. Add 2. Subtract 3. Multiply 4. Divide 5. Compare 6. Exit\n");
		printf("Choice: ");
		scanf("%d", &choice);

		if(choice >= 1 && choice <= 5){
			printf("First fraction (a/b): ");
			if(readFraction(&n1, &d1) == 0){
				printf("Denominator cannot be zero.\n\n");
				continue;
			}
			printf("Second fraction (a/b): ");
			if(readFraction(&n2, &d2) == 0){
				printf("Denominator cannot be zero.\n\n");
				continue;
			}
		}

		switch(choice){
			case 1:
				operate('+', n1, d1, n2, d2, &rn, &rd);
				printf("Result: %d/%d = ", rn, rd);
				printMixed(rn, rd);
				printf("\n\n");
				break;
			case 2:
				operate('-', n1, d1, n2, d2, &rn, &rd);
				printf("Result: %d/%d = ", rn, rd);
				printMixed(rn, rd);
				printf("\n\n");
				break;
			case 3:
				operate('*', n1, d1, n2, d2, &rn, &rd);
				printf("Result: %d/%d = ", rn, rd);
				printMixed(rn, rd);
				printf("\n\n");
				break;
			case 4:
				if(operate('/', n1, d1, n2, d2, &rn, &rd) == 0){
					printf("Cannot divide by zero.\n\n");
				} else{
					printf("Result: %d/%d = ", rn, rd);
					printMixed(rn, rd);
					printf("\n\n");
				}
				break;
			case 5: {
				int cmp = compare(n1, d1, n2, d2);
				if(cmp < 0){
					printf("%d/%d < %d/%d\n\n", n1, d1, n2, d2);
				} else if(cmp > 0){
					printf("%d/%d > %d/%d\n\n", n1, d1, n2, d2);
				} else{
					printf("%d/%d = %d/%d\n\n", n1, d1, n2, d2);
				}
				break;
			}
			case 6:
				printf("Goodbye!\n");
				break;
			default:
				printf("Invalid choice.\n\n");
		}
	}while(choice != 6);

	return 0;
}

int gcd(int a, int b){
	if(a < 0) a = -a;
	if(b < 0) b = -b;
	while(b != 0){
		int temp = b;
		b = a % b;
		a = temp;
	}
	return a;
}

void normalize(int *num, int *den){
	if(*num == 0){
		*den = 1;
		return;
	}
	if(*den < 0){
		*num = -(*num);
		*den = -(*den);
	}
	int g = gcd(*num, *den);
	*num = *num / g;
	*den = *den / g;
}

int readFraction(int *num, int *den){
	if(scanf("%d/%d", num, den) != 2 || *den == 0){
		return 0;
	}
	normalize(num, den);
	return 1;
}

// When numerators and denominators are large (like 40000 * 50000 = 2000000000 or bigger),
// multiplying them directly can exceed the 32-bit int limit (2,147,483,647) and cause integer overflow.
// If we cross-reduce first using gcd(n1, d2) and gcd(n2, d1) before multiplying,
// the numbers stay much smaller and overflow is avoided.
int operate(char op, int n1, int d1, int n2, int d2, int *rn, int *rd){
	switch(op){
		case '+':
			*rn = n1 * d2 + n2 * d1;
			*rd = d1 * d2;
			break;
		case '-':
			*rn = n1 * d2 - n2 * d1;
			*rd = d1 * d2;
			break;
		case '*':
			*rn = n1 * n2;
			*rd = d1 * d2;
			break;
		case '/':
			if(n2 == 0){
				return 0;
			}
			*rn = n1 * d2;
			*rd = d1 * n2;
			break;
		default:
			return 0;
	}
	normalize(rn, rd);
	return 1;
}

int compare(int n1, int d1, int n2, int d2){
	normalize(&n1, &d1);
	normalize(&n2, &d2);
	int left = n1 * d2;
	int right = n2 * d1;
	if(left < right) return -1;
	if(left > right) return 1;
	return 0;
}

void printMixed(int num, int den){
	normalize(&num, &den);
	if(den == 1){
		printf("%d", num);
		return;
	}
	int whole = num / den;
	int rem = num % den;
	if(whole != 0){
		if(rem < 0) rem = -rem;
		printf("%d %d/%d", whole, rem, den);
	} else{
		printf("%d/%d", num, den);
	}
}
