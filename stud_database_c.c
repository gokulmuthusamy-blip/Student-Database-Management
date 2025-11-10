#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include "main.h"
static int student=0;
int main()
{
	st *hptr=0;
	char op,ch;

      printf("+-------------------------------+\n");
      printf("|  ***STUDENT DATABASE MENU***  |\n");
      printf("+-------------------------------+\n");
      printf("|     A/a:Add new record        |\n");
      printf("|     D/d:Delete a record       |\n");
      printf("|     P/p:Show the list         |\n");
      printf("|     M/m:Modify new record     |\n");
      printf("|     S/s:save                  |\n");
      printf("|     E/e:Exit                  |\n");
      printf("|     O/o:sort the list         |\n");
      printf("|     F/f:Delete all the record |\n");
      printf("|     L/l:reverse the list      |\n");
      printf("+-------------------------------+\n");

      label:printf("enter your choice:\n");
      scanf(" %c",&ch);

      switch(ch^32)
      {
	      case 'A':
		      add_middle(&hptr);
		      goto label;
		      break;
	      case 'P':

		      print(hptr);
		      goto label;
		      break;
	      case 'S':
		      save(hptr);
                      printf("*****SAVED*****\n");
		      goto label;
		      break;
              case 'O':
                      sorting(hptr);
		      goto label;
		      break;

	      case 'E':
		      printf("+-------------------------------+\n");
		      printf("|     S/s:save and exit         |\n");
		      printf("|     E/e:exit without saving   |\n");
		      printf("+-------------------------------+\n");

		      char v;
		      printf("enter the choice:\n");
		      scanf(" %c",&v);

		      if((v=='S')||(v=='s'))
		      {
			      printf("*****SAVED SUCCESSFULLY*****\n");
			      save(hptr);
		      }
		      else if((v=='R')||(v=='r'))
		      {
			      return 0;
		      }
		      goto label;
		      break;
	      case 'F':

			      printf("do you want to delete all the record y/n \n");
			      scanf(" %c",&op);

		      if((op=='Y')||(op=='y'))
		      {
                      del_all(&hptr);
		      printf("*****DELETED SUCCESSFULLY*****\n");
		      }
		      goto label;
		      break;
	      case 'M':
		      search_mod(&hptr);
		      goto label;
		      break;

	      case 'L':
                      printf("+-------------------------------+\n");
                      printf("|      reversing the list       |\n");
                      printf("+-------------------------------+\n");
                      printf("| roll |     Name    |   marks  |\n");
                      printf("+-------------------------------+\n");

		      rev_node(hptr);
		      goto label;
		      break;
	      case 'D':
		      printf("+-------------------------------+\n");
		      printf("| R/r:enter the roll to delete  |\n");
		      printf("| N/n:enter the name to Delete  |\n");
		      printf("+-------------------------------+\n");

		      char c;
		      printf("enter the choices:");
		      scanf(" %c",&c);
		      int n;


		      if((c=='R')||(c=='r'))
		      {

			      printf("enter the roll to delete:");
			      scanf(" %d",&n);

			      FILE *fp=fopen("del.txt","w");
			      fprintf(fp,"%d",n);
			      fclose(fp);

			      del_roll(&hptr,n);
			      printf("*****DELETED SUCCESSFULLY*****\n");
		      }
		      else if((c=='N')||(c=='n'))
		      {
			      char ch[10];
			      printf("enter the name to delete:");
			      scanf(" %s",ch);
			      del_name(&hptr,ch);
		      }
		      goto label;
		      break;

      }

}
void add_middle(st **ptr)
{
	st *temp;
	temp=(st*)malloc(sizeof(st));

	printf("enter the roll,name,marks\n");
	scanf("%s %f",temp->name,&temp->marks);

	FILE *fp=fopen("del.txt","r");

	if(fp==NULL)
	{
		temp->roll=++student;
	}
	else
	{
		fscanf(fp,"%d",&temp->roll);
		fclose(fp);
		remove("del.txt");
	}

	if((*ptr==0)||(temp->roll<((*ptr)->roll)))
	{
		temp->next=*ptr;
		*ptr=temp;
	}
	else
	{
		st *last=*ptr;

		while((last->next!=0)&&(temp->roll > last->next->roll))
			last=last->next;

		temp->next=last->next;
		last->next=temp;
	}
}
void print(st *ptr)
{
	   printf("+-------------------------------+\n");
           printf("|      showing the list         |\n");
	   printf("+-------------------------------+\n");
           printf("| roll |     Name    |   marks  |\n");
           printf("+-------------------------------+\n");
	while(ptr!=0)
	{

	   printf("|%4d  |  %-11s|%8.2f  |\n",ptr->roll,ptr->name,ptr->marks);
           printf("+-------------------------------+\n");

		ptr=ptr->next;
	}
}
void save(st *ptr)
{
	FILE *fp=fopen("main.txt","w");
        while(ptr!=0)

	while(ptr!=0)
	{
		fprintf(fp,"|%4d  |  %-11s|%8.2f  |\n",ptr->roll,ptr->name,ptr->marks);
		ptr=ptr->next;
	}
	fclose(fp);
}
int count_node(st *ptr)
{
	int c=0;
	while(ptr!=0)
	{
		++c;
		ptr=ptr->next;
	}
	return c;
}
void sorting(st *ptr)
{
    printf("+-------------------------------+\n");
    printf("|       S/s: sort by name       |\n");
    printf("|    E/e: sort by percentage    |\n");
    printf("+-------------------------------+\n");

    int c, i, j;
    char sort;

    printf("Enter your choice: ");
    scanf(" %c", &sort);

    c = count_node(ptr);
    if (c == 0) {
        printf("List is empty.\n");
        return;
    }

    st **p = malloc(c * sizeof(st*));
    if (p == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    st *temp = ptr;
    for (i = 0; i < c; i++) {
        p[i] = temp;
        temp = temp->next;
    }

    if (sort == 'S' || sort == 's') {
        for (i = 0; i < c - 1; i++) {
            for (j = i + 1; j < c; j++) {
                if (strcmp(p[i]->name, p[j]->name) > 0) {
                    temp = p[i];
                    p[i] = p[j];
                    p[j] = temp;
                }
            }
        }
    }
    else if (sort == 'E' || sort == 'e') {
        for (i = 0; i < c - 1; i++) {
            for (j = i + 1; j < c; j++) {
                if (p[i]->marks > p[j]->marks) {
                    temp = p[i];
                    p[i] = p[j];
                    p[j] = temp;
                }
            }
        }
    }
    else {
        printf("Invalid choice.\n");
        free(p);
        return;
    }

    printf("+-------------------------------------+\n");
    printf("| Roll | Name         | Marks         |\n");
    printf("+-------------------------------------+\n");
    for (i = 0; i < c; i++) {
        printf("|%4d  |  %-11s|%8.2f  |\n", p[i]->roll, p[i]->name, p[i]->marks);
    }
    printf("+-------------------------------------+\n");
    printf("***** SORTING SUCCESSFULLY *****\n");

    free(p);
}

void del_roll(st **ptr,int n)
{
	st *prev,*temp;
	temp=*ptr;

	while(temp!=0)
	{
		if(temp->roll==n)
		{
			if(temp==*ptr)
				*ptr=temp->next;
			else
				prev->next=temp->next;

			free(temp);
			return;
		}
		else
		{
			prev=temp;
			temp=temp->next;
		}
	}
}
void del_name(st **ptr,char *ch)
{
	st *prev,*temp;
	temp=*ptr;

	while(temp!=0)
	{
		if(strcmp(temp->name,ch)==0)
		{
			if(temp==*ptr)
				*ptr=temp->next;
			else
				prev->next=temp->next;

			free(temp);
			return;
		}
		else
		{
			prev=temp;
			temp=temp->next;
		}
	}

}
void del_all(st **ptr)
{
	st *temp;
	while(*ptr!=0)
	{
		temp=*ptr;
		*ptr=temp->next;
		free(temp);
	}
}
void rev_node(st *ptr)
{
	if(ptr!=0)
	{
		rev_node(ptr->next);
		printf("|%4d  |  %-11s|%8.2f  |\n",ptr->roll,ptr->name,ptr->marks);
		printf("+-------------------------------+\n");
	}
}
void search_mod(st **ptr)
{
	printf("+-------------------------------+\n");
	printf("| Enter which record to search  |\n");
	printf("|        for modification       |\n");
	printf("+-------------------------------+\n");
	printf("|     R/r:To search rollno      |\n");
	printf("|     N/n:To search name        |\n");
	printf("|     B/b:percentage based      |\n");
	printf("+-------------------------------+\n");

	char s;int num;char n[20];float f;

	printf("enter your choice:");
	scanf(" %c",&s);

	st *temp=NULL;

		if(s=='R'||s=='r')
		{
			printf("enter the roll to search:");
			scanf(" %d",&num);
			temp=searchroll(*ptr,num);
		}
		else if(s=='N'||s=='n')
		{
			printf("enter the name to search:");
			scanf(" %s",n);
			temp=searchname(*ptr,n);
		}
		else if(s=='B'||s=='b')
		{
			printf("enter the marks to modify:");
			scanf(" %f",&f);
			temp=searchmarks(*ptr,f);
		}
		if(temp==NULL)
		{
			printf("record not found\n");
			return;
		}
		else
		{
			printf("record found....\n");
		}

	printf("+-------------------------------+\n");
	printf("| Enter which record to modify  |\n");
	printf("+-------------------------------+\n");
	printf("|     N/n:To search name        |\n");
	printf("|     P/p:percentage based      |\n");
	printf("+-------------------------------+\n");

	char choice;
	printf("enter your choice:");
	scanf(" %c",&choice);

	if(choice=='N'||choice=='n')
	{
		printf("enter the new name:");
		scanf(" %s",n);
		strcpy(temp->name,n);
	}

	if(choice=='P'||choice=='p')
	{
	    printf("enter the new marks:");
                scanf(" %f",&f);
		temp->marks=f;
	}
}
st *searchroll(st *ptr,int roll)
{
	while(ptr!=0)
	{
		if(ptr->roll==roll)
			return ptr;
		ptr=ptr->next;
	}
	return 0;

}
st *searchname(st *ptr,char *name)
{
        while(ptr!=0)
        {
                if(strcmp(ptr->name,name)==0)
                        return ptr;
                ptr=ptr->next;
        }
        return 0;

}
st *searchmarks(st *ptr,float marks)
{
        while(ptr!=0)
        {
                if(ptr->marks==marks)
                        return ptr;
                ptr=ptr->next;
        }
        return 0;

}
