#include<stdio.h>
int insertMoney(int price, int *in10, int *in20, int *in50, int *in100);
int makeChange(int amount, int *s10, int *s20, int *s50, int *out10, int *out20, int *out50);
void showStock(int juice, int chips, int biscuit, int c10, int c20, int c50, int c100);

int main(){
	int juice = 2, chips = 2, biscuit = 2;
	int c10 = 0, c20 = 4, c50 = 1, c100 = 0;
	int choice;

	do{
		printf("1. Juice (Rs 70, %d left)\n", juice);
		printf("2. Chips (Rs 50, %d left)\n", chips);
		printf("3. Biscuit (Rs 30, %d left)\n", biscuit);
		printf("4. Stock report\n");
		printf("5. Exit\n");
		printf("Choice: ");
		scanf("%d", &choice);

		switch(choice){
			case 1:
			case 2:
			case 3: {
				int price = 0;
				int *itemStock = NULL;
				if(choice == 1){
					price = 70;
					itemStock = &juice;
				} else if(choice == 2){
					price = 50;
					itemStock = &chips;
				} else{
					price = 30;
					itemStock = &biscuit;
				}

				if(*itemStock <= 0){
					printf("Out of stock.\n\n");
					break;
				}

				int in10, in20, in50, in100;
				int paid = insertMoney(price, &in10, &in20, &in50, &in100);
				if(paid == 0){
					printf("Cancelled.\n\n");
					break;
				}

				c10 += in10;
				c20 += in20;
				c50 += in50;
				c100 += in100;

				int change = paid - price;
				int out10, out20, out50;
				if(makeChange(change, &c10, &c20, &c50, &out10, &out20, &out50) == 1){
					(*itemStock)--;
					printf("Enjoy! Change Rs %d: 50 x %d, 20 x %d, 10 x %d\n\n", change, out50, out20, out10);
				} else{
					c10 -= in10;
					c20 -= in20;
					c50 -= in50;
					c100 -= in100;
					printf("Cannot make change. Rs %d returned.\n\n", paid);
				}
				break;
			}
			case 4:
				showStock(juice, chips, biscuit, c10, c20, c50, c100);
				printf("\n");
				break;
			case 5:
				printf("Machine off.\n");
				break;
			default:
				printf("Invalid choice.\n\n");
		}
	}while(choice != 5);

	return 0;
}

int insertMoney(int price, int *in10, int *in20, int *in50, int *in100){
	*in10 = 0;
	*in20 = 0;
	*in50 = 0;
	*in100 = 0;
	int total = 0;

	while(total < price){
		int note;
		printf("Insert (10/20/50/100, 0 to cancel) [Rs %d due]: ", price - total);
		scanf("%d", &note);

		if(note == 0){
			*in10 = 0;
			*in20 = 0;
			*in50 = 0;
			*in100 = 0;
			return 0;
		} else if(note == 10){
			(*in10)++;
			total += 10;
		} else if(note == 20){
			(*in20)++;
			total += 20;
		} else if(note == 50){
			(*in50)++;
			total += 50;
		} else if(note == 100){
			(*in100)++;
			total += 100;
		} else{
			printf("Invalid denomination.\n");
		}
	}
	return total;
}

// Greedy "biggest coin first" fails when change is Rs 80 and stock is 50 x 1, 20 x 4, 10 x 0:
// taking 50 first leaves Rs 30, which cannot be made with 20s, even though 20 x 4 = 80 works.
// makeChange checks all valid combinations of (u50, u20, u10) within available stock and picks
// the valid one that uses the fewest total coins.
int makeChange(int amount, int *s10, int *s20, int *s50, int *out10, int *out20, int *out50){
	int bestCoins = 1000000;
	int b10 = 0, b20 = 0, b50 = 0;
	int found = 0;

	for(int u50 = 0; u50 <= *s50; u50++){
		if(u50 * 50 > amount) break;
		for(int u20 = 0; u20 <= *s20; u20++){
			int rem = amount - (u50 * 50 + u20 * 20);
			if(rem < 0) break;
			if(rem % 10 == 0){
				int u10 = rem / 10;
				if(u10 <= *s10){
					int coins = u50 + u20 + u10;
					if(coins < bestCoins){
						bestCoins = coins;
						b50 = u50;
						b20 = u20;
						b10 = u10;
						found = 1;
					}
				}
			}
		}
	}

	if(found == 1){
		*s50 -= b50;
		*s20 -= b20;
		*s10 -= b10;
		*out50 = b50;
		*out20 = b20;
		*out10 = b10;
		return 1;
	}
	return 0;
}

void showStock(int juice, int chips, int biscuit, int c10, int c20, int c50, int c100){
	int cash = c10 * 10 + c20 * 20 + c50 * 50 + c100 * 100;
	printf("Items: juice %d, chips %d, biscuit %d\n", juice, chips, biscuit);
	printf("Coins: 10 x %d, 20 x %d, 50 x %d, 100 x %d (cash Rs %d)\n", c10, c20, c50, c100, cash);
}
