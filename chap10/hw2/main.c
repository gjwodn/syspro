#include <stdio.h>
#include <stdlib.h>

struct node {
	int data;
	struct node *next;
};

void addq(struct node *head, struct node *tail, int data) {
	struct node *new_node = (struct node *)malloc(sizeof(struct node));
	if (new_node == NULL) {
		perror("malloc");
		exit(1);
	}
	new_node->data = data;
	new_node->next = tail;

	struct node *curr = head;
	while (curr->next != tail) {
		curr = curr->next;
	}
	curr->next = new_node;
}

int delete(struct node *head, struct node *tail) {
	if (head->next == tail) {
		return -1;
	}
	struct node *del_node = head->next;
	int data = del_node->data;
	head->next = del_node->next;
	free(del_node);
	return data;
}

int main() {
	struct node *head = (struct node *)malloc(sizeof(struct node));
	struct node *tail = (struct node *)malloc(sizeof(struct node));
	head->next = tail;
	tail->next = NULL;

	int data;
	while (scanf("%d", &data) == 1 && data > 0) {
		addq(head, tail, data);
}

printf("Print queue\n");
while (head->next != tail) {
	printf("%d", delete(head, tail));
	if (head->next != tail) {
		printf("\n");
	}
}

free(head);
free(tail);
return 0;
}
