#include <stdio.h> 
#include <stdlib.h.>
#include <string.h>

struct Spell {
	char name[21];
	char description[101];
	int level;
	int range;
	int hitbonus;
	int damageRoll;
	int damageRepear;
	int damageBonus;
};

void dice4(int num, int bonus);
void dice6(int num, int bonus);
void dice8(int num, int bonus);
void dice10(int num, int bonus);
void dice10alt(int num, int bonus);
void dice12(int num, int bonus);
void dice20(int num, int bonus);
void clear_input_buffer(void);

void dice4(int num, int bonus) {

	int sum = 0;
	int max = 4;
	int min = 1;
	

	for (int i = 0; i < num; i++){
		sum = rand() % (max - min + 1) + min;
		
		sum = sum + bonus;

		printf("Dice %d rolled a %d\n", (i + 1), sum);
	}
	
}

void dice6(int num, int bonus) {
	
	int sum = 0;
	int max = 6;
	int min = 1;

	for (int i = 0; i < num; i++) {
		sum = rand() % (max - min + 1) + min;

		sum = sum + bonus;

		printf("Dice %d rolled a %d\n", (i + 1), sum);
	}
}

void dice8(int num, int bonus) {

	int sum = 0;
	int max = 8;
	int min = 1;

	for (int i = 0; i < num; i++) {
		sum = rand() % (max - min + 1) + min;

		sum = sum + bonus;

		printf("Dice %d rolled a %d\n", (i + 1), sum);
	}
}

void dice10(int num, int bonus) {

	int sum = 0;
	int max = 10;
	int min = 1;

	for (int i = 0; i < num; i++) {
		sum = rand() % (max - min + 1) + min;

		sum = sum + bonus;

		printf("Dice %d rolled a %d\n", (i + 1), sum);
	}
}

void dice10alt(int num, int bonus) {

	int sum = 0;
	int max = 10;
	int min = 1;

	for (int i = 0; i < num; i++) {
		sum = rand() % (max - min + 1) + min;

		sum = sum + (bonus * 10);

		printf("Dice %d rolled %d percent\n", (i + 1), (sum * 10));
	}
}

void dice12(int num, int bonus) {

	int sum = 0;
	int max = 12;
	int min = 1;

	for (int i = 0; i < num; i++) {
		sum = rand() % (max - min + 1) + min;

		sum = sum + bonus;

		printf("Dice %d rolled a %d\n", (i + 1), sum);
	}
}


void dice20(int num, int bonus) {

	int sum = 0;
	int max = 20;
	int min = 1;

	for (int i = 0; i < num; i++) {
		sum = rand() % (max - min + 1) + min;
		
		if (sum == 20) {
			printf("Natural 20, lucky roll!\n");
		}
		if (sum == 1) {
			printf("Natural 1, Critical failure...\n");
		}


		sum = sum + bonus;

		printf("Dice %d rolled a %d\n", (i + 1), sum);
	}
}

void clear_input_buffer(void) {
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}

void diceroll() {
	int num1 = 0;
	int choice = 0;
	int cbonus = 0;
	int pathchoice = 1;
	int spellspecific = 0;
	int spelloption = 0;
	int spellslot = 1;

	int acsum = 0;
	int acmax = 20;
	int acmin = 1;

	int enemy = 0;

	void (*f[7])(int num, int bonus) = { dice4, dice6, dice8, dice10, dice10alt, dice12, dice20 };
	struct Spell spellism[9] = {
	{ "Fireball", "Throws a ball of fire at your enemy.",6,150,0,1,2,0},
	{"Cloud of Daggers", "Fills a 5 foot cubed area with damaging knives.",2,60,2,3,3,0},
	{"Death Touch", "Touch your oponent to deal massive damage",8,5,8,2,6,10},
	{"empty", "no description", 0, 0, 0, 0, 0, 0},
	{"empty", "no description", 0, 0, 0, 0, 0, 0 },
	{"empty", "no description", 0, 0, 0, 0, 0, 0 },
	{"empty", "no description", 0, 0, 0, 0, 0, 0 },
	{"empty", "no description", 0, 0, 0, 0, 0, 0 },
	{"empty", "no description", 0, 0, 0, 0, 0, 0},
	};

	while (pathchoice != 0) {

		printf("Welcome to the DnD Magic Manager.\nInput 1 to use spells\nInput 2 to just roll dice\nInput 0 to exit\n");
		scanf_s("%d", &pathchoice);


		if (pathchoice == 1) {

			spellspecific = 1;

			while (spellspecific != 0) {
				printf("Input 1 to see spell description\nInput 2 to cast spell\nInput 3 to replace/add a spell\nInput 0 to exit\n");
				scanf_s("%d", &spelloption);

				spellslot = 1;

				if (spelloption == 0) {
					//do nothing, exit loop
					spellspecific = 0;
				}
				else if (spelloption == 1) {

					/// DO NOT TOUCH
					printf("Select a spell to see its stats (1-9)\n");
					scanf_s("%d", &spellslot);

					if (spellslot > 9 || spellslot < 1) {
						printf("That is not a useable slot. Only slots 1-9 exist.\n");
						break;
					}

					printf("\n%s\n", spellism[spellslot - 1].name);
					printf("%s\n", spellism[spellslot - 1].description);
					printf("Level: %d\n", spellism[spellslot - 1].level);
					printf("Range (In Feet): %d\n", spellism[spellslot - 1].range);
					printf("Accuracy Modifier: %d\n", spellism[spellslot - 1].hitbonus);
					printf("Rolls a (%d) type dice %d times\n", spellism[spellslot - 1].damageRoll, spellism[spellslot - 1].damageRepear);
					printf("Damage Modifier: %d\n\n", spellism[spellslot - 1].damageBonus);
				
				}
				else if (spelloption == 2) {

					printf("Select which spell slot to cast(1-9)\n");
					scanf_s("%d", &spellslot);

					if (spellslot > 9 || spellslot < 1) {
						printf("That is not a useable slot. Only slots 1-9 exist.\n");
						break;
					}

					if (spellism[spellslot - 1].damageRoll > 8 || spellism[spellslot - 1].damageRoll < 1) {
						printf("This spell has a invalid dice used. Redo spell slot %d so that it uses a valid dice type.\n", spellslot);
						break;
					}

					printf("\nYou casted %s\n", spellism[spellslot - 1].name);

					printf("What is the target's armour class?\n");
					scanf_s("%d", &enemy);

				

					acsum = rand() % (acmax - acmin + 1) + acmin + spellism[spellslot - 1].hitbonus;

					if (acsum >= enemy) {
						printf("The spell hit the enemy!\n");
						f[(spellism[spellslot - 1].damageRoll) - 1](spellism[spellslot - 1].damageRepear, spellism[spellslot - 1].damageBonus);
						printf("\n");
					}
					else {
						printf("The spell failled...\n\n");
					}
				}
				else if (spelloption == 3) {

					printf("Select which spell slot to change(1-9)\n");
					scanf_s("%d", &spellslot);

					if (spellslot > 9 || spellslot < 1) {
						printf("That is not a useable slot. Only slots 1-9 exist.\n");
						break;
					}

					clear_input_buffer();
					

					printf("What is the new name of the spell? (20 character limit)\n");
					fgets(spellism[spellslot - 1].name, sizeof(spellism[spellslot - 1].name), stdin);
					spellism[spellslot - 1].name[strcspn(spellism[spellslot - 1].name, "\n")] = '\0';

					printf("What is the new description of the spell? (100 character limit)\n");
					fgets(spellism[spellslot - 1].description, sizeof(spellism[spellslot - 1].description), stdin);
					spellism[spellslot - 1].description[strcspn(spellism[spellslot - 1].description, "\n")] = '\0';

					printf("What is the level of the new spell? (1 - 99)\n");
					scanf_s("%2d", &spellism[spellslot - 1].level);
					
					printf("What is the range of the new spell? (In Feet) (1 - 999)\n");
					scanf_s("%3d", &spellism[spellslot - 1].range);

					printf("What is the accuracy modifer of the new spell?(1-99)\n");
					scanf_s("%2d", &spellism[spellslot - 1].hitbonus);

					printf("What is the number for the type of dice you roll for damage?\n(1 = d4, 2 = d6, 3 = d8, 4 = d10, 6 = d12, 7 = d20)\n");
					scanf_s("%d", &spellism[spellslot - 1].damageRoll);

					printf("How many times do you roll the dice for damage?\n");
					scanf_s("%d", &spellism[spellslot - 1].damageRepear);

					printf("What is the damage bonus for the spell?\n");
					scanf_s("%d", &spellism[spellslot - 1].damageBonus);

					//fgets is just scan but only ends at enter or new line, so takes in spaces
				}


				else {
					printf("Not a acceptable input. Try again.\n");
				}
				
			}
		}

		else if (pathchoice == 2) {

			choice = 1;


			while (choice != 8) {

				printf("What type of dice do you want to roll?\n(1 = d4, 2 = d6, 3 = d8, 4 = d10, 5 = d10percentile, 6 = d12, 7 = d20)\n");
				printf("or input 0 to exit\n");
				scanf_s("%d", &choice);

				if (choice == 0) {
					// do nothing, exit loop
					break;
				}
				else
				{

					if (choice >= 1 && choice <= 7) {

						printf("How many dice do you want to roll?\n");
						scanf_s("%d", &num1);
						printf("\n");

						printf("Input bonuses as positive integers and disadvantage rolls as negative integers:\n");
						scanf_s("%d", &cbonus);

						f[choice - 1](num1, cbonus);
						printf("\n");
					}
					else {
						printf("That is not a acceptable answer. Only insert 1-7.\n");
					}
				}
			}
		}
		else if (pathchoice == 0) {
			printf("Exiting the program...");
		}
		else {
			printf("Not a acceptable input. Try again.\n");


		}
	}
}
