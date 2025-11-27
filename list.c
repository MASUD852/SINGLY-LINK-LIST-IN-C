#include<stdio.h>
#include<stdlib.h>
struct Node{
    int data;
    struct Node *next;
};
//THIS IS THE CONSTRUCTOR 
struct Node *create_node(int data, struct Node *next){
    struct Node *node=(struct Node*)malloc(sizeof(struct Node));
    if(node==NULL){
        printf("NO MEMORY IS CREATED YET\n");
        exit(0);
    }
    node->data=data;
    node->next=next;
    return node;
}
struct Node *prepend(struct Node *head, int data){
    struct Node *new_node=create_node(data,head);
    return new_node;
    //THE TIME COMPLEXITY IS O(1)
}
struct Node *append(struct Node *head, int data){
    struct Node *new_node=create_node(data,NULL);
    if(head==NULL){
        return new_node;
    }
    struct Node *target_node=head;
    while (target_node->next!=NULL)
    {
        target_node=target_node->next;
    }
    target_node->next=new_node;
    return head;
    //THE WORST CASE TIME COMPLEXITY IS O(n)
    
}
struct Node *insert(struct Node *head, struct Node *node, int data){
    struct Node *new_node=create_node(data,NULL);
    if(head==NULL){
        return new_node;
    }
    if(node==NULL){
        return head;
    }
    struct Node *next_node=node->next;
    node->next=new_node;
    new_node->next=next_node;
    return head;
    //THE TIME COMPLEXITY IS O(1)
}
struct Node *search(struct Node *head, int data){
    struct Node *target_node=head;
    while (target_node!=NULL)
    {
        if(target_node->data==data){
            break;
        }
        target_node=target_node->next;
    }
    return target_node;
    /**
     * THE BEST CASE TIME COMPLEXITY IS O(1)
     * THE WORST CASE TIME COMPLEXITY IS O(n)
     */
    
}
struct Node *delete_node(struct Node *head, struct Node *node){
    if(head==NULL || node==NULL){
        return head;
    }
    if(head==node){
        struct Node *temp=head->next;
        free(node);
        return temp;
    }
    struct Node *target_node=head;
    while (target_node!=NULL)
    {
        if(target_node->next==node){
            break;
        }
        target_node=target_node->next;
    }
    if(target_node==NULL){
        return head;
    }
    target_node->next=node->next;
    free(node);
    return head;
    /**
     * THE BEST CASE TIME COMPLEXITY IS O(1)
     * THE WORST CASE TIME COMPLEXITY IS O(n)
     */
}
void printList(struct Node *head){
    while (head!=NULL)
    {
        printf("MEMORY ADDRESS[%p]\tDATA:%d\n",head,head->data);
        head=head->next;
    }
    
}
void free_memory(struct Node *head){
    if(head==NULL){
        return;
    }
    free_memory(head->next);
    free(head);
}
int main(){
    struct Node *head=create_node(10,NULL);
    head=prepend(head,20);
    head=prepend(head,30);
    head=prepend(head,40);
    head=prepend(head,50);
    head=append(head,100);
    head=append(head,200);
    head=append(head,300);
    struct Node *result1=search(head,50);
    if(result1!=NULL){
        printf("THE NODE IS FOUND THAT IS:%d\n",result1->data);
    }else{
        printf("THE NODE IS NOT FOUND\n");
    }
    head=insert(head,result1,1000);
    head=insert(head,search(head,300),5000);
    head=insert(head,search(head,100),10000);
    head=delete_node(head,result1);
    head=delete_node(head,search(head,5000));
    head=delete_node(head,search(head,40));
    printList(head);
    free_memory(head);
    return 0;
}