#include<stdio.h>
int isLeap(int y);
int daysInMonth(int m, int y);
int isValidDate(int d, int m, int y);
void nextDay(int *d, int *m, int *y);
void addDays(int *d, int *m, int *y, int k, int *friday13);
int dayOfWeek(int d, int m, int y);
void printDayName(int w);

int main(){
	int d, m, y, k, friday13;
	do{
		printf("Enter date (dd mm yyyy): ");
		scanf("%d %d %d", &d, &m, &y);
		if(isValidDate(d, m, y) == 0){
			printf("Invalid date.\n");
		}
	}while(isValidDate(d, m, y) == 0);

	int w = dayOfWeek(d, m, y);
	printf("%02d-%02d-%04d is a ", d, m, y);
	printDayName(w);
	printf(".\n");

	do{
		printf("Days to add (0-30000): ");
		scanf("%d", &k);
	}while(k < 0 || k > 30000);

	addDays(&d, &m, &y, k, &friday13);

	if(y > 2100){
		printf("Result is beyond the year 2100.\n");
	} else{
		int nw = dayOfWeek(d, m, y);
		printf("New date: %02d-%02d-%04d (", d, m, y);
		printDayName(nw);
		printf(")\n");
		printf("Friday the 13ths passed: %d\n", friday13);
	}
	return 0;
}

int isLeap(int y){
	if((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)){
		return 1;
	}
	return 0;
}

int daysInMonth(int m, int y){
	switch(m){
		case 1: case 3: case 5: case 7: case 8: case 10: case 12:
			return 31;
		case 4: case 6: case 9: case 11:
			return 30;
		case 2:
			if(isLeap(y)){
				return 29;
			}
			return 28;
		default:
			return 0;
	}
}

int isValidDate(int d, int m, int y){
	if(y < 1900 || y > 2100){
		return 0;
	}
	if(m < 1 || m > 12){
		return 0;
	}
	int maxD = daysInMonth(m, y);
	if(d < 1 || d > maxD){
		return 0;
	}
	return 1;
}

void nextDay(int *d, int *m, int *y){
	(*d)++;
	if(*d > daysInMonth(*m, *y)){
		*d = 1;
		(*m)++;
		if(*m > 12){
			*m = 1;
			(*y)++;
		}
	}
}

// Calling dayOfWeek() inside the k-iteration loop would recount all days from 1 Jan 1900
// on every single step, turning an O(k) loop into O(k * total_days) and wasting huge time.
// Since the weekday simply advances by 1 each day (w = (w + 1) % 7), calling dayOfWeek()
// once at the start and updating the weekday variable is much faster.
void addDays(int *d, int *m, int *y, int k, int *friday13){
	*friday13 = 0;
	int curDay = dayOfWeek(*d, *m, *y);
	for(int i = 0; i < k; i++){
		nextDay(d, m, y);
		curDay = (curDay + 1) % 7;
		if(*d == 13 && curDay == 4){
			(*friday13)++;
		}
	}
}

int dayOfWeek(int d, int m, int y){
	int totalDays = 0;
	for(int yr = 1900; yr < y; yr++){
		if(isLeap(yr)){
			totalDays += 366;
		} else{
			totalDays += 365;
		}
	}
	for(int mo = 1; mo < m; mo++){
		totalDays += daysInMonth(mo, y);
	}
	totalDays += (d - 1);
	return totalDays % 7;
}

void printDayName(int w){
	switch(w){
		case 0: printf("Monday"); break;
		case 1: printf("Tuesday"); break;
		case 2: printf("Wednesday"); break;
		case 3: printf("Thursday"); break;
		case 4: printf("Friday"); break;
		case 5: printf("Saturday"); break;
		case 6: printf("Sunday"); break;
	}
}
