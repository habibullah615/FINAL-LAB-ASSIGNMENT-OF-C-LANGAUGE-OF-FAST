#include<stdio.h>
void swap(int *x, int *y);
void sortSides(int *a, int *b, int *c);
int isTriangle(int a, int b, int c);
void classify(int a, int b, int c, int *sideType, int *angleType);
double mySqrt(double x);
void areaPerimeter(int a, int b, int c, double *area, int *perimeter);

int main(){
	int a, b, c;
	printf("Enter three sides: ");
	scanf("%d %d %d", &a, &b, &c);

	sortSides(&a, &b, &c);
	printf("Sorted: %d %d %d\n", a, b, c);

	if(isTriangle(a, b, c) == 0){
		printf("Not a valid triangle.\n");
	} else{
		int sType, aType;
		classify(a, b, c, &sType, &aType);

		printf("Type: ");
		if(sType == 0) printf("equilateral, ");
		else if(sType == 1) printf("isosceles, ");
		else printf("scalene, ");

		if(aType == 0) printf("acute\n");
		else if(aType == 1) printf("right\n");
		else printf("obtuse\n");

		double area;
		int perimeter;
		areaPerimeter(a, b, c, &area, &perimeter);
		printf("Perimeter: %d Area: %.4f\n", perimeter, area);
		printf("sqrt(2) = %.6f\n", mySqrt(2.0));
	}

	int maxP;
	do{
		printf("Enter maximum perimeter (3-300): ");
		scanf("%d", &maxP);
	}while(maxP < 3 || maxP > 300);

	printf("Right triangles:\n");
	int totalTri = 0, rightTri = 0;
	for(int i = 1; i <= maxP / 3; i++){
		for(int j = i; j <= (maxP - i) / 2; j++){
			int maxK = maxP - i - j;
			if(i + j - 1 < maxK){
				maxK = i + j - 1;
			}
			for(int k = j; k <= maxK; k++){
				totalTri++;
				if(i * i + j * j == k * k){
					printf("(%d, %d, %d)\n", i, j, k);
					rightTri++;
				}
			}
		}
	}
	printf("Triangles with perimeter <= %d: %d (right: %d)\n", maxP, totalTri, rightTri);

	return 0;
}

void swap(int *x, int *y){
	int temp = *x;
	*x = *y;
	*y = temp;
}

void sortSides(int *a, int *b, int *c){
	if(*a > *b) swap(a, b);
	if(*b > *c) swap(b, c);
	if(*a > *b) swap(a, b);
}

int isTriangle(int a, int b, int c){
	if(a <= 0 || b <= 0 || c <= 0){
		return 0;
	}
	if(a + b > c){
		return 1;
	}
	return 0;
}

// mySqrt returns a floating-point approximation, so small rounding errors can make
// mySqrt(a*a + b*b) slightly off from c and fail an exact == check.
// Comparing integers directly (a*a + b*b == c*c) is exact and has no precision issues.
void classify(int a, int b, int c, int *sideType, int *angleType){
	if(a == b && b == c){
		*sideType = 0;
	} else if(a == b || b == c || a == c){
		*sideType = 1;
	} else{
		*sideType = 2;
	}

	int lhs = a * a + b * b;
	int rhs = c * c;
	if(lhs > rhs){
		*angleType = 0;
	} else if(lhs == rhs){
		*angleType = 1;
	} else{
		*angleType = 2;
	}
}

double mySqrt(double x){
	if(x <= 0.0){
		return 0.0;
	}
	double guess = x;
	if(guess < 1.0){
		guess = 1.0;
	}
	while(1){
		double nextGuess = (guess + x / guess) / 2.0;
		double diff = guess - nextGuess;
		if(diff < 0.0) diff = -diff;
		if(diff < 1e-12){
			return nextGuess;
		}
		guess = nextGuess;
	}
}

void areaPerimeter(int a, int b, int c, double *area, int *perimeter){
	*perimeter = a + b + c;
	double s = *perimeter / 2.0;
	*area = mySqrt(s * (s - a) * (s - b) * (s - c));
}
