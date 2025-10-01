#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ukuran 26

struct trie
{
	struct trie *pos[ukuran];
	char descript[101];
	bool cek;
};

struct trie *create()
{
	struct trie *make = (struct trie*)malloc(sizeof(struct trie));
	make->cek = false;
	
	for (int i = 0; i < ukuran; i++) 
	{
		make->pos[i] = NULL;
    }
	return make;
}

void menu()
{
	puts("1. Release a new slang word");
	puts("2. Search a slang word");
	puts("3. View all slang words starting with certain prefix word");
	puts("4. View all slang words");
	puts("5. Exit");
	
	return;
}

void new_slang(struct trie *akar, char *word, char expl[101])
{
	int indeks;
	struct trie *current = akar;
	
	for(int i = 0; word[i] != NULL; i++)
	{
		indeks = word[i] - 'a';
		
		if(!current->pos[indeks])
		{
			current->pos[indeks] = create();
		}
		
		current = current->pos[indeks];
	}
	
	if(current->cek != false)
	{
		puts("");
		puts("Successfully updated a slang word.");
		puts("Press enter to continue...");
		getchar();
	}
	else
	{
		puts("");
		puts("Successfully released new slang word.");
		puts("Press enter to continue...");
		getchar();
	}
	current->cek = true;
	strcpy(current->descript, expl);
}

void by_prefix(struct trie *current, char *word, char *temp, int i, int &ptr)
{
	if(current->cek == true)
	{
		temp[i] = NULL;
		printf("%d. %s\n", ptr, temp);
		ptr++;
	}
	
	for(int j = 0; j < ukuran; j++)
	{
		if(current->pos[j])
		{
			temp[i] = j + 'a';
			
			by_prefix(current->pos[j], word, temp, i+1, ptr);
		}
	}
}

void search_slang(struct trie *akar, char *word, int select, int &ptr)
{
	int i;
	int indeks;
	int len = strlen(word);
	char temp[len+1];
	struct trie *current = akar;
	
	for(i = 0; word[i] != NULL; i++)
	{
		indeks = word[i] - 'a';
		
		if(!current->pos[indeks] && select == 2)
		{
			printf("\nThere is no word \"%s\" in the dictionary.\n", word);
			puts("Press enter to continue...");
			getchar();
			return;
		}
		else if(!current->pos[indeks] && select == 3)
		{
			printf("\nThere is no prefix \"%s\" in the dictionary.\n", word);
			puts("Press enter to continue...");
			getchar();
			return;
		}
		
		temp[i] = word[i];
		current = current->pos[indeks];
	}
	temp[i] = NULL;
	
	switch(select)
	{
		case 2:
		{
			if(current != NULL && current->cek == true)
			{
				puts("");
				printf("Slang word  : %s\n", word);
				printf("Description : %s\n", current->descript);
				printf("\nPress enter to continue...");
				getchar();
			}
			else
			{
				printf("\nThere is no word \"%s\" in the dictionary.\n", word);
				puts("Press enter to continue...");
				getchar();
			}
			break;
		}
		case 3:
		{
			puts("");
			printf("Words starts with \"%s\":\n", word);
			by_prefix(current, word, temp, i, ptr);
			puts("");
			puts("Press enter to continue...");
			getchar();
			break;
		}
		default:
		{
			break;
		}
	}
}

void show_all(struct trie *current, char *word, int i, int &ptr)
{
	if(current->cek == true && current->cek != NULL)
	{
		if(ptr == 1)
		{
			puts("\nList of all slang words in the dictionary:");
		}
		
		word[i+1] = NULL;
		printf("%d. %s\n", ptr, word);
		ptr++;
	}
	
	for(int j = 0; j < ukuran; j++)
	{
		if(current->pos[j])
		{
			word[i] = j + 'a';
			word[i+1] = NULL;
			
			show_all(current->pos[j], word, i+1, ptr);
		}
	}
	
	if(ptr == 1)
	{
		puts("\nThere is no slang word yet in the dictionary.");
		puts("Press enter to continue...");
	}
}

int main()
{
	struct trie *akar = create();
	
	bool vld;
	int invld = 0;
	int ptr = 1;
	int select;
	char word[101];
	char expl[101];
	
	do
	{
		system("cls");
		vld = true;
		memset(expl, '\0', sizeof(word));
		invld = 0;
		ptr = 1;
		select = 0;
		
		menu();
		printf("Select: ");
		scanf("%d", &select);getchar();
		switch(select)
		{
			case 1:
			{
				while(vld == true)
				{
					system("cls");
					memset(word, '\0', sizeof(word));
					menu();
					printf("Select: %d\n", select);
					
					printf("Input a new slang word [Must be more than 1 characters and contains no space]: ");
					scanf("%[^\n]", word);getchar();
					int len = strlen(word);
					
					if(len == NULL || invld == 1)
					{
						invld = 1;
						break;
					}
					else if(len < 2)
					{
						vld = false;
					}
					else
					{
						for(int i = 0; i < len; i++)
						{
							if(word[i] >= 'A' && word[i] <= 'Z')
							{
								word[i] = word[i] + 32;
							}
							else if(!(word[i] >= 'a' && word[i] <= 'z'))
							{
								vld = false;
								break;
							}
							
							if(word[i] == ' ')
							{
								vld = false;
								break;
							}
						}
					}
					if(vld == true)
					{
						break;
					}
					else
					{
						vld = true;
					}
				}
				while(vld == true && invld != 1)
				{
					system("cls");
					menu();
					printf("Select: %d\n", select);
					printf("Input a new slang word [Must be more than 1 characters and contains no space]: %s\n", word);
					
					printf("Input a new slang word description [Must be more than 2 words]: ");
					scanf("%[^\n]", expl);getchar();
					int len = strlen(expl);
					
					vld = false;
					
					for(int i = 0; i < len; i++)
					{
						if(i >= 1)
						{
							if(expl[i] == ' ' && expl[i-1] != ' ' && expl[i-1] != NULL && expl[i+1] != NULL && expl[i+1] != ' ')
							{
								vld = true;
								break;
							}
						}
					}
					if(vld == true && expl[0] != ' ')
					{
						break;
					}
					else
					{
						vld = true;
					}
				}
				if(invld == 0)
				{
					new_slang(akar, word, expl);
				}
				else
				{
					puts("");
					puts("There is no word");
					puts("Press enter to continue...");
					getchar();
				}
				break;
			}
			case 2:
			{
				while(vld == true)
				{
					system("cls");
					memset(word, '\0', sizeof(word));
					menu();
					printf("Select: %d\n", select);
					
					printf("Input a slang word to be searched [Must be more than 1 characters and contains no space]: ");
					scanf("%[^\n]", word);getchar();
					int len = strlen(word);
					
					if(len == NULL)
					{
						invld = 1;
						break;
					}
					else if(len < 2)
					{
						vld = false;
					}
					else
					{
						for(int i = 0; i < len; i++)
						{
							if(word[i] >= 'A' && word[i] <= 'Z')
							{
								word[i] = word[i] + 32;
							}
							else if(!(word[i] >= 'a' && word[i] <= 'z'))
							{
								vld = false;
								break;
							}
							
							if(word[i] == ' ')
							{
								vld = false;
								break;
							}
						}
					}
					if(vld == true)
					{
						break;
					}
					else
					{
						vld = true;
					}
				}
				
				if(invld == 0)
				{
					search_slang(akar, word, select, ptr);
				}
				else
				{
					puts("");
					puts("There is no word \"\" in the dictionary");
					puts("Press enter to continue...");
					getchar();
				}
				break;
			}
			case 3:
			{
				while(vld == true)
				{
					system("cls");
					memset(word, '\0', sizeof(word));
					menu();
					printf("Select: %d\n", select);
					
					printf("Input a prefix to be searched: ");
					scanf("%[^\n]", word);getchar();
					int len = strlen(word);
					
					if(len == NULL || invld == 1)
					{
						invld = 1;
						break;
					}
					else if(len < 1)
					{
						vld = false;
					}
					else
					{
						for(int i = 0; i < len; i++)
						{
							if(word[i] >= 'A' && word[i] <= 'Z')
							{
								word[i] = word[i] + 32;
							}
							else if(!(word[i] >= 'a' && word[i] <= 'z'))
							{
								vld = false;
								break;
							}
							
							if(word[i] == ' ')
							{
								vld = false;
								break;
							}
						}
					}
					if(vld == true)
					{
						break;
					}
					else
					{
						vld = true;
					}
				}
				if(invld == 0)
				{
					search_slang(akar, word, select, ptr);
				}
				else
				{
					puts("");
					puts("There is no word \"\" in the dictionary");
					puts("Press enter to continue...");
					getchar();
				}
				break;
			}
			case 4:
			{
				show_all(akar, word, 0, ptr);
				if(ptr != 1)
				{
					puts("\nPress enter to continue...");
				}
				getchar();
				break;
			}
			case 5:
			{
				break;
			}
			default:
			{
				break;
			}
		}
	}while(select != 5);
	
	system("cls");
	puts("Thank you... Have a nice day :)");
	
	return 0;
}
