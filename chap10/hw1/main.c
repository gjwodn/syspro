#include <stdio.h>
#include <stdlib.h>

struct node {
	int data;
	struct node *next;
};

void push(struct node *top, int data) {
	struct node *new_node = (struct node *)malloc(sizeof(struct node));
	if (new_node == NULL) {
		perror("malloc");
		exit(1);
	}
	new_node->data = data;
	new_node->next = top->next;
	top->next = new_node;
}

int pop(struct node *top) {
	if (top->next == NULL) {
		return -1; // 스택이 비어있을 경우
	}
	struct node *del_node = top->next;
	int data = del_node->data;
	top->next = del_node->next;
	free(del_node);
	return data;
}

int main() {	
	struct node *top = (struct node *)malloc(sizeof(struct node));
	top->next = NULL;

	int data;
	while (scanf("%d", &data) == 1 && data > 0) {
		push(top, data);
	}

	printf("Print stack\n");
	while (top->next != NULL) {
		printf("%d", pop(top));
		if (top->next != NULL) {
			printf("\n");
		}
	}

	free(top);
	return 0;
}
