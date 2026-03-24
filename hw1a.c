/*ONOMATEPWNYMO: AIKATERINI PAPOUTSOGLOU
  AEM: 03682 */
//HOMEWORK 1A


#include<stdio.h>
#include<math.h>
#include "hw1.h"

int main (int argc, char *argv[]) {
	
	int number_choice, range_Of_Grade[10]={0}, seperation_Grade, low, high, multitude, first_num, second_num,
	 right_Answer, false_Answer, not_Found_Answer, star, papaki, pavla, i, j, hundreds, decades, ones; 
	char answer, answer_Array[NUM_QUESTIONS], students_Answer[NUM_STUDENTS][NUM_QUESTIONS], letter_of_choice;
	double answer_penalty, grades_Of_Students[NUM_STUDENTS][3]={{0}}, suma, standard_Deviation_Grade, mean;

	
	/*Read the number of choices */

    	do
   			{
				printf("Enter number of choices:\n");
				scanf("%d", &number_choice);
   			 }
	while (number_choice<1 || number_choice>26);

	printf("Max choice: '%c'\n", number_choice+64);

	/*Read the correct choices*/

	printf("Enter answer key:\n");
	
	/*save the correct answers in a array*/

	for(i=0; i<NUM_QUESTIONS; i++)
	{
		scanf(" %c", &answer);

			if(answer>='A' && answer<=number_choice+64)
				{
				answer_Array[i]= answer;
				}

			else 
				{
				printf("Error. Enter value A-%c:\n", number_choice+64);
				i--;
        		}
	}

	/*Read the false penalty */
	printf("Enter wrong answer penalty:\n");

	do 
		{

			scanf("%lf", &answer_penalty);

				if(answer_penalty>0)
					{
						printf("Error. Enter non-positive value:\n");
					}

		}
	while (answer_penalty>0);

	/*Read the students' answers*/
	
	 printf("Enter student answers:\n");
	for (i=0; i<NUM_STUDENTS; i++)
	
	{
       for (j=0; j<NUM_QUESTIONS; j++)
		{
            
               do
			   {
				   scanf(" %c", &answer);
				   if ((answer<'A' && answer!='-') || answer>number_choice+64)
				   {
					   printf("Error. Enter valid answer:\n");
   					//    j--;
					   
				    }
				    else 
					{
			            students_Answer[i][j]= answer;
					
				    }
			    }
				while ( answer>number_choice+64 || (answer<'A' && answer!='-'));
			
		} 
    }

	for(i=0; i<NUM_STUDENTS; i++)
	{
		for(j=0; j<NUM_QUESTIONS; j++)
		{

			if (students_Answer[i][j]==answer_Array[j])
				{
					grades_Of_Students[i][0]++;
				}
			
			else if(students_Answer[i][j]!='-')
				{	
					grades_Of_Students[i][1]++;
				}
			
		}

	} 
	
    /*Calculate the grades for students*/
 	for(i=0; i<NUM_STUDENTS; i++)
		{
		grades_Of_Students[i][2]= fmax(0,(((grades_Of_Students[i][0]+(grades_Of_Students[i][1])*answer_penalty))*10)/NUM_QUESTIONS);
		}

	for(i=0; i<NUM_STUDENTS; i++)
		{
			mean+=(grades_Of_Students[i][2]/NUM_STUDENTS);
		}
	
    /*Calculate the standard deviation for student*/
	for (i=0; i<NUM_STUDENTS; i++)
		{
			suma+=pow(grades_Of_Students[i][2]-mean,2);
		}
	
			standard_Deviation_Grade= sqrt(suma/NUM_STUDENTS);
	
	
	for (i=0; i<NUM_STUDENTS; i++)
	{
			
    	/*seperate the students based on their grade*/
			seperation_Grade=floor(grades_Of_Students[i][2]);
	
	    if (seperation_Grade==10)
			{
		   		 range_Of_Grade[seperation_Grade-1]++;
	    	}
	
	    else if(seperation_Grade!=10)
			{
		    	range_Of_Grade[seperation_Grade]++;
        	}
		
	}
/*Print the menu of choices*/
	do
	{
		printf("\n");
		printf("[M/m] Print mean\n");
		printf("[S/s] Print standard deviation\n");
		printf("[G/g] Print grade range\n");
		printf("[I/i] Print student info in range\n");
		printf("[H/h] Draw histogram\n");
		printf("[Q/q] Quit\n");
		
		scanf(" %c", &letter_of_choice);

		switch (letter_of_choice)
		{
			case 'm':
			case 'M':
			{

				printf("%.2lf", mean);
				printf("\n##\n");
				break;

			}

			case 's':
			case 'S':
			{

				printf("%.2lf", standard_Deviation_Grade);
				printf("\n##\n");
				break;

			}

			case 'g':
			case 'G':
			 {

				multitude= 0;

				do
				{

					printf("Enter grade range:\n");
				    scanf("%d-%d", &low, &high);

				} while ((low<0 || high>10) || low>=high);
				
				for(i=low; i<high; i++)
				{
					multitude+= range_Of_Grade[i];
				}
				
				printf("%d", multitude);
				printf("\n##\n");
				break;

			}

			case 'i':
			case 'I': 
			{
				do 
					{
				      printf("Enter index range:");
				      scanf("%d-%d", &first_num, &second_num);
                	} while (first_num>NUM_STUDENTS && first_num<0 && second_num>=NUM_STUDENTS && first_num>second_num && first_num==second_num);
//while(first_num < 0 || first_num >= NUM_STUDENTS || first_num >= second_num || second_num >= NUM_STUDENTS);
				for (i=first_num; i<=second_num; i++)
				{

					not_Found_Answer= NUM_QUESTIONS-(grades_Of_Students[i][0]+grades_Of_Students[i][1]);
					right_Answer= grades_Of_Students[i][0];
					false_Answer=grades_Of_Students[i][1];
					
					printf("\n");
					printf("%03d:%4d,%4d,", i, right_Answer, false_Answer);
					if(grades_Of_Students[i][2]==10)
					printf("%4d,%6.2lf",not_Found_Answer, grades_Of_Students[i][2]);
					else{
					printf("%4d, %5.2lf",not_Found_Answer, grades_Of_Students[i][2]);
					}
				}

				printf("\n\n##\n");
				break;

			}

			case 'h':
			case 'H':
				{
					
                    for(seperation_Grade=0; seperation_Grade<=9; seperation_Grade++)
					{
				        printf("[%2d,%2d", seperation_Grade, seperation_Grade+1);
				
				        if (seperation_Grade<9)
							{
					       	 printf("): ");
				        	}
				
				        else if (seperation_Grade==9)
							{
					       	 printf("]: ");
				        	}
				    
						hundreds=range_Of_Grade[seperation_Grade]/100;
						decades=(range_Of_Grade[seperation_Grade]-hundreds*100)/10;
						ones=(range_Of_Grade[seperation_Grade]-decades*10-hundreds*100);

						for(papaki=0; papaki<hundreds; papaki++)
						 {
							printf("@");
						 }


						 for(star=0; star<decades; star++)
						 {
							printf("*");
						 }
						   
						 for(pavla=0; pavla<ones; pavla++)
						 {
							printf("-");
						 }
                       
					printf("\n");

			    }
                printf("\n##\n");
			}

			case 'q':
			case 'Q':
				{
					break;
				}
			
			default:
				{
					printf("Error. Invalid option.\n");
					break;
		    	}
		} 

	} 
	while ((letter_of_choice!='q')&&(letter_of_choice!='Q'));

	return (0);
}
