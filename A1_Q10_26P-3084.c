#include<stdio.h>
int isLeap(int y);
int daysInMonth(int m, int y);
int dayOfWeek(int d, int m, int y);
void printMonthName(int m);
void printMonth(int m, int y);
void yearSummary(int y, int *friday13, int *sundayStarts, int *longestGap);

int main(){
	int m, y;
	do{
		printf("Enter month and year (mm yyyy, 1900-2100): ");
		scanf("%d %d", &m, &y);
	}while(m < 1 || m > 12 || y < 1900 || y > 2100);

	printMonth(m, y);

	int friday13, sundayStarts, longestGap;
	yearSummary(y, &friday13, &sundayStarts, &longestGap);
	printf("In %d: %d Friday the 13th(s), %d month(s) start on a Sunday,\n", y, friday13, sundayStarts);
	printf("longest gap between two Friday the 13ths: %d days\n", longestGap);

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

void printMonthName(int m){
	switch(m){
		case 1: printf("January"); break;
		case 2: printf("February"); break;
		case 3: printf("March"); break;
		case 4: printf("April"); break;
		case 5: printf("May"); break;
		case 6: printf("June"); break;
		case 7: printf("July"); break;
		case 8: printf("August"); break;
		case 9: printf("September"); break;
		case 10: printf("October"); break;
		case 11: printf("November"); break;
		case 12: printf("December"); break;
	}
}

// We find the weekday of the 1st day once and count every empty space and date printed.
// Since a week has 7 days, whenever the cell count becomes a multiple of 7, Sunday is reached and we print a new line.
void printMonth(int m, int y){
	printMonthName(m);
	printf(" %d\n", y);
	printf(" Mo  Tu  We  Th  Fr  Sa  Su\n");

	int startDay = dayOfWeek(1, m, y);
	int totalDays = daysInMonth(m, y);
	int cells = 0;

	for(int i = 0; i < startDay; i++){
		printf("    ");
		cells++;
	}

	for(int d = 1; d <= totalDays; d++){
		char mark = ' ';
		if(d == 13 && (cells % 7) == 4){
			mark = '*';
		}
		printf("%3d%c", d, mark);
		cells++;

		if(cells % 7 == 0 && d < totalDays){
			printf("\n");
		}
	}
	printf("\n");
}

void yearSummary(int y, int *friday13, int *sundayStarts, int *longestGap){
	*friday13 = 0;
	*sundayStarts = 0;
	*longestGap = 0;

	int prevFri = -1;
	int dayOfYear = 0;

	for(int m = 1; m <= 12; m++){
		int firstDay = dayOfWeek(1, m, y);
		if(firstDay == 6){
			(*sundayStarts)++;
		}

		int days = daysInMonth(m, y);
		int day13 = (firstDay + 12) % 7;
		if(day13 == 4){
			(*friday13)++;
			int curFri = dayOfYear + 13;
			if(prevFri != -1){
				int gap = curFri - prevFri;
				if(gap > *longestGap){
					*longestGap = gap;
				}
			}
			prevFri = curFri;
		}
		dayOfYear += days;
	}
}
