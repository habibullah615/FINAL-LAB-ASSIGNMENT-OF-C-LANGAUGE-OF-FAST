#include<stdio.h>
void splitDigits(int n,int *d1, int *d2, int *d3 ,int *d4);
void swap(int *x,int *y);
void sortDescending(int *a,int *b, int *c, int *d);
int kaprekarStep(int n, int *big, int *small);
int stepsTo6174(int n, int show);

int main(){
	int n,d1,d2,d3,d4,valid=0;
	do{
		printf("Enter a 4-digit number (1000-9999): ");
		scanf("%d",&n);
		if(n<1000 || n>9999){
			printf("Invalid number. Try again.\n");
		} else{
			splitDigits(n,&d1, &d2, &d3, &d4);
			if(d1==d2 && d2==d3 && d3==d4){
				printf("All digits are the same. Try again.\n");
			} else{
				valid=1;
			}
		}
	}while(valid==0);

	int total=stepsTo6174(n,1);
	printf("Reached 6174 in %d step(s).\n\n",total);

	int maxSteps=0,smallestNum=0,countMax=0,totalAll=0;
	for(int i=1000;i<=9999;i++){
		splitDigits(i,&d1,&d2,&d3,&d4);
		if(d1==d2 && d2==d3 && d3==d4){
			continue;
		}
		int s=stepsTo6174(i,0);
		totalAll=totalAll+s;
		if(s>maxSteps){
			maxSteps=s;
			smallestNum=i;
			countMax=1;
		} else if(s==maxSteps){
			countMax++;
		}
	}
	printf("Maximum steps: %d\n",maxSteps);
	printf("Smallest number with max steps: %d\n",smallestNum);
	printf("Numbers with max steps: %d\n",countMax);
	printf("Total steps of all valid numbers: %d\n",totalAll);
	return 0;
}

void swap(int *x,int *y){
	int temp=*x;
	*x=*y;
	*y=temp;
}

void splitDigits(int n,int *d1, int *d2, int *d3, int *d4){
	*d1=n/1000;
	*d2=(n/100)%10;
	*d3=(n/10)%10;
	*d4=n%10;
}

// 4 values have 24 orders and 5 swaps give 2^5=32 outcomes which is enough.
// First two ifs sort pairs (a,b) and (c,d), next two put max in a and min in d, last sorts b and c.
void sortDescending(int *a,int *b, int *c,int *d){
	if(*a<*b)
		swap(a,b);
	if(*c<*d)
		swap(c,d);
	if(*a<*c)
		swap(a,c);
	if(*b<*d)
		swap(b,d);
	if(*b<*c)
		swap(b,c);
}

int kaprekarStep(int n, int *big, int *small){
	int p, q, r, s;
	splitDigits(n, &p, &q, &r, &s);
	sortDescending(&p, &q, &r, &s);
	*big   = p*1000 + q*100 + r*10 + s;
	*small = s*1000 + r*100 + q*10 + p;
	return *big - *small;
}

int stepsTo6174(int n, int show){
	int count = 0;
	int big, small;
	while (n != 6174){
		int result;
		result = kaprekarStep(n, &big, &small);
		count++;
		if (show == 1){
			printf("Step %d: %04d - %04d = %04d\n", count, big, small, result);
		}
		n = result;
	}
	return count;
}
