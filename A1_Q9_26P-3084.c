#include<stdio.h>
long long nextCollatz(long long n);
int collatzLength(long long n, long long *peak);
void printSequence(long long n);
void longestChain(int low, int high, int *start, int *length);
void highestPeak(int low, int high, int *start, long long *peak);

int main(){
	long long n;
	do{
		printf("Enter n (1-1000000): ");
		scanf("%lld", &n);
	}while(n < 1 || n > 1000000);

	printSequence(n);
	long long peak;
	int steps = collatzLength(n, &peak);
	printf("Steps: %d Peak: %lld\n", steps, peak);

	int low, high;
	do{
		printf("Enter range (low high), 1 <= low <= high <= 1000000: ");
		scanf("%d %d", &low, &high);
	}while(low < 1 || high > 1000000 || low > high);

	int maxStart, maxLen;
	longestChain(low, high, &maxStart, &maxLen);
	printf("Longest chain: starts at %d (%d steps)\n", maxStart, maxLen);

	int peakStart;
	long long maxPeak;
	highestPeak(low, high, &peakStart, &maxPeak);
	printf("Highest peak: starts at %d (peak %lld)\n", peakStart, maxPeak);

	return 0;
}

long long nextCollatz(long long n){
	if(n % 2 == 0){
		return n / 2;
	}
	return 3 * n + 1;
}

int collatzLength(long long n, long long *peak){
	int steps = 0;
	long long cur = n;
	*peak = n;
	while(cur != 1){
		cur = nextCollatz(cur);
		steps++;
		if(cur > *peak){
			*peak = cur;
		}
	}
	return steps;
}

void printSequence(long long n){
	long long cur = n;
	int count = 1;
	printf("%lld", cur);
	while(cur != 1){
		cur = nextCollatz(cur);
		if(count % 10 == 0){
			printf("\n-> %lld", cur);
		} else{
			printf(" -> %lld", cur);
		}
		count++;
	}
	printf("\n");
}

void longestChain(int low, int high, int *start, int *length){
	*start = low;
	*length = -1;
	long long dummyPeak;
	for(int i = low; i <= high; i++){
		int len = collatzLength(i, &dummyPeak);
		if(len > *length){
			*length = len;
			*start = i;
		}
	}
}

void highestPeak(int low, int high, int *start, long long *peak){
	*start = low;
	*peak = -1;
	for(int i = low; i <= high; i++){
		long long p;
		collatzLength(i, &p);
		if(p > *peak){
			*peak = p;
			*start = i;
		}
	}
}
