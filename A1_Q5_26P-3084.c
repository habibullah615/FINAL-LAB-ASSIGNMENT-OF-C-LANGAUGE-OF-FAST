#include<stdio.h>
int sumProperDivisors(int n);
int isPrime(int n);
void classifyRange(int low, int high, int *deficient, int *perfect, int *abundant, int *primes);
void mostAbundant(int low, int high, int *number, int *excess);
int printAmicablePairs(int low, int high);

int main(){
	int low, high;
	do{
		printf("Enter range (low high), 2 <= low <= high <= 100000: ");
		scanf("%d %d", &low, &high);
	}while(low < 2 || high > 100000 || low > high);

	int deficient, perfect, abundant, primes;
	classifyRange(low, high, &deficient, &perfect, &abundant, &primes);

	int bestNum, maxExcess;
	mostAbundant(low, high, &bestNum, &maxExcess);

	printf("Deficient: %d\n", deficient);
	printf("Perfect: %d\n", perfect);
	printf("Abundant: %d\n", abundant);
	printf("Primes: %d\n", primes);
	if(bestNum == -1){
		printf("Most abundant: none\n");
	} else{
		printf("Most abundant: %d (excess %d)\n", bestNum, maxExcess);
	}

	printf("Amicable pairs:\n");
	int totalPairs = printAmicablePairs(low, high);
	printf("Total pairs: %d\n", totalPairs);

	return 0;
}

int sumProperDivisors(int n){
	if(n <= 1){
		return 0;
	}
	int sum = 1;
	for(int i = 2; i * i <= n; i++){
		if(n % i == 0){
			sum += i;
			if(i != n / i){
				sum += n / i;
			}
		}
	}
	return sum;
}

int isPrime(int n){
	if(n < 2){
		return 0;
	}
	if(sumProperDivisors(n) == 1){
		return 1;
	}
	return 0;
}

void classifyRange(int low, int high, int *deficient, int *perfect, int *abundant, int *primes){
	*deficient = 0;
	*perfect = 0;
	*abundant = 0;
	*primes = 0;

	for(int n = low; n <= high; n++){
		int s = sumProperDivisors(n);
		if(s < n){
			(*deficient)++;
		} else if(s == n){
			(*perfect)++;
		} else{
			(*abundant)++;
		}

		if(isPrime(n) == 1){
			(*primes)++;
		}
	}
}

void mostAbundant(int low, int high, int *number, int *excess){
	*number = -1;
	*excess = -1;
	for(int n = low; n <= high; n++){
		int s = sumProperDivisors(n);
		int diff = s - n;
		if(diff > 0 && diff > *excess){
			*excess = diff;
			*number = n;
		}
	}
}

int printAmicablePairs(int low, int high){
	int count = 0;
	for(int a = low; a <= high; a++){
		int b = sumProperDivisors(a);
		if(b > a && b <= high){
			if(sumProperDivisors(b) == a){
				printf("(%d, %d)\n", a, b);
				count++;
			}
		}
	}
	return count;
}
