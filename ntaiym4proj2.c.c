#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_SIZE 301

typedef struct {
    char *items;
    size_t capacity;
    size_t top;
} Stack;

static int stack_init(Stack *stack) {
    stack->capacity = 8;
    stack->top = 0;
    stack->items = malloc(stack->capacity * sizeof(*stack->items));

    return stack->items != NULL;
}

static int stack_is_empty(const Stack *stack) {
    return stack->top == 0;
}

static int stack_push(Stack *stack, char value) {
    if (stack->top == stack->capacity) {
        size_t new_capacity = stack->capacity * 2;
        char *new_items = realloc(stack->items, new_capacity * sizeof(*new_items));

        if (new_items == NULL) {
            return 0;
        }

        stack->items = new_items;
        stack->capacity = new_capacity;
    }

    stack->items[stack->top++] = value;
    return 1;
}

static char stack_peek(const Stack *stack) {
    return stack->items[stack->top - 1];
}

static void stack_pop(Stack *stack) {
    if (!stack_is_empty(stack)) {
        stack->top--;
    }
}

static void stack_clear(Stack *stack) {
    stack->top = 0;
}

static void print_indent(size_t count) {
    for (size_t i = 0; i < count; i++) {
        putchar(' ');
    }
}

static char matching_opening(char closing) {
    switch (closing) {
        case ')': return '(';
        case '}': return '{';
        case ']': return '[';
        case '>': return '<';
        default: return '\0';
    }
}

static char matching_closing(char opening) {
    switch (opening) {
        case '(': return ')';
        case '{': return '}';
        case '[': return ']';
        case '<': return '>';
        default: return '\0';
    }
}

static int is_opening(char value) {
    return value == '(' || value == '{' || value == '[' || value == '<';
}

static int is_closing(char value) {
    return value == ')' || value == '}' || value == ']' || value == '>';
}

static void check_expression(const char *input, Stack *stack) {
    size_t position = 0;
    int valid = 1;

    stack_clear(stack);

    while (input[position] != '\0') {
        char current = input[position];

        if (is_opening(current)) {
            if (!stack_push(stack, current)) {
                fprintf(stderr, "Could not grow the stack.\n");
                return;
            }
        } else if (is_closing(current)) {
            if (stack_is_empty(stack)) {
                print_indent(position);
                printf("^ missing %c\n", matching_opening(current));
                valid = 0;
                break;
            }

            if (stack_peek(stack) != matching_opening(current)) {
                print_indent(position);
                printf("^ expecting %c\n", matching_closing(stack_peek(stack)));
                valid = 0;
                break;
            }

            stack_pop(stack);
        }

        position++;
    }

    if (valid && stack_is_empty(stack)) {
        printf("Expression is balanced\n");
    } else if (valid) {
        print_indent(strlen(input));
        printf("^ missing %c\n", matching_closing(stack_peek(stack)));
    }
}

int main(void) {
    char input[INPUT_SIZE];
    Stack stack;

    if (!stack_init(&stack)) {
        fprintf(stderr, "Could not initialize the stack.\n");
        return EXIT_FAILURE;
    }

    while (1) {
        printf("\nEnter input to check or q to quit\n");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "q") == 0 || strcmp(input, "Q") == 0) {
            break;
        }

        printf("%s\n", input);
        check_expression(input, &stack);
    }

    free(stack.items);
    printf("\nGoodbye\n");
    return EXIT_SUCCESS;
}
