
#include<stdio.h>
#include<stdlib.h>

struct node
{
    int data;
    struct node *next;
    struct node *prev;
};

struct node *current=NULL;
struct node *start=NULL;
int n;

void create_DLL()
{
    int i=0;

    do
    {
        struct node *nn;
        nn=(struct node*)malloc(sizeof(struct node));

        nn->next=NULL;
        nn->prev=NULL;

        printf("enter the data\n");
        scanf("%d",&nn->data);

        if(start==NULL)
        {
            start=nn;
            current=nn;
            i++;
        }
        else
        {
            current->next=nn;
            nn->prev=current;
            current=nn;
            i++;
        }

    }while(i<n);
}

void display()
{
    struct node *temp=start;

    if(start==NULL)
    {
        printf("Linked list is empty");
        return;
    }

    while(temp->next!=NULL)
    {
        printf("%d\t",temp->data);
        temp=temp->next;
    }

    printf("%d",temp->data);
}

void INS_DLL_BEG()
{
    struct node *nn;

    nn=(struct node*)malloc(sizeof(struct node));

    printf("enter the data to be inserted at beginning.\n");
    scanf("%d",&nn->data);

    nn->prev=NULL;
    nn->next=start;

    if(start==NULL)
    {
        start=nn;
        current=nn;
    }
    else
    {
        start->prev=nn;
        start=nn;
    }
}

void INS_DLL_POS()
{
    struct node *nn,*temp;
    int pos,i;

    nn=(struct node*)malloc(sizeof(struct node));

    printf("Enter the position to insert:\n");
    scanf("%d",&pos);

    printf("Enter the data:\n");
    scanf("%d",&nn->data);

    nn->next=NULL;
    nn->prev=NULL;

    if(pos<1)
    {
        printf("Invalid position");
        free(nn);
        return;
    }

    if(pos==1)
    {
        nn->next=start;

        if(start!=NULL)
            start->prev=nn;
        else
            current=nn;

        start=nn;
        return;
    }

    temp=start;

    for(i=1;i<pos-1 && temp!=NULL;i++)
    {
        temp=temp->next;
    }

    if(temp==NULL)
    {
        printf("Invalid position");
        free(nn);
        return;
    }

    nn->next=temp->next;
    nn->prev=temp;

    if(temp->next!=NULL)
        temp->next->prev=nn;
    else
        current=nn;

    temp->next=nn;

    printf("Node inserted successfully");
}

void INS_DLL_END()
{
    struct node *nn;

    nn=(struct node*)malloc(sizeof(struct node));

    nn->next=NULL;

    printf("enter the data to be inserted at END.\n");
    scanf("%d",&nn->data);

    if(start==NULL)
    {
        nn->prev=NULL;
        start=nn;
        current=nn;
    }
    else
    {
        nn->prev=current;
        current->next=nn;
        current=nn;
    }
}

void DEL_DLL_BEG()
{
    struct node *temp;

    if(start==NULL)
    {
        printf("linked list is empty");
    }
    else
    {
        temp=start;
        start=start->next;

        if(start!=NULL)
            start->prev=NULL;
        else
            current=NULL;

        free(temp);

        printf("linked list at beg deleted");
    }
}

void DEL_DLL_END()
{
    struct node *temp;

    if(start==NULL)
    {
        printf("Linked list is empty");
    }
    else if(start->next==NULL)
    {
        temp=start;
        start=NULL;
        current=NULL;

        free(temp);

        printf("Last node deleted");
    }
    else
    {
        temp=current;

        current=current->prev;
        current->next=NULL;

        free(temp);

        printf("Node deleted at end");
    }
}

void DEL_DLL_POS()
{
    struct node *temp,*del;
    int pos,i;

    if(start==NULL)
    {
        printf("Linked list is empty");
        return;
    }

    printf("Enter the position to delete:\n");
    scanf("%d",&pos);

    if(pos<1)
    {
        printf("Invalid position");
        return;
    }

    if(pos==1)
    {
        temp=start;
        start=start->next;

        if(start!=NULL)
            start->prev=NULL;
        else
            current=NULL;

        free(temp);

        printf("Node deleted successfully");
        return;
    }

    temp=start;

    for(i=1;i<pos && temp!=NULL;i++)
    {
        temp=temp->next;
    }

    if(temp==NULL)
    {
        printf("Invalid position");
        return;
    }

    del=temp;

    del->prev->next=del->next;

    if(del->next!=NULL)
        del->next->prev=del->prev;
    else
        current=del->prev;

    free(del);

    printf("Node deleted successfully");
}

int main()
{
    int ch;

    printf("Enter the size of LINKED LIST:\n");
    scanf("%d",&n);

    if(n<0)
    {
        printf("Invalid size");
        return 0;
    }

    create_DLL();

    do
    {
        printf("\n\n----- DOUBLY LINKED LIST OPERATIONS -----\n");

        printf("1. Display Linked List\n");
        printf("2. Insertion at Beginning\n");
        printf("3. Insertion at End\n");
        printf("4. Insertion at a Position\n");
        printf("5. Deletion at Beginning\n");
        printf("6. Deletion at End\n");
        printf("7. Deletion at a Position\n");
        printf("8. Exit\n");

        printf("\nEnter your choice:\n");
        scanf("%d",&ch);

        switch(ch)
        {
            case 1:
                display();
                break;

            case 2:
                INS_DLL_BEG();
                break;

            case 3:
                INS_DLL_END();
                break;

            case 4:
                INS_DLL_POS();
                break;

            case 5:
                DEL_DLL_BEG();
                break;

            case 6:
                DEL_DLL_END();
                break;

            case 7:
                DEL_DLL_POS();
                break;

            case 8:
                printf("Exiting the program...");
                break;

            default:
                printf("Invalid choice! Please try again.");
        }

    }while(ch!=8);

    return 0;
}
