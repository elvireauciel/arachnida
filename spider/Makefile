.PHONY: clean fclean

NAME := spider

CC := cc

CFLAGS := -Wall -Wextra -Werror -Wpedantic -g

SOURCES := parser.c

OBJECTS := $(SOURCES:.c=.o)

$(NAME): $(OBJECTS)
		$(CC) $(CFLAGS) -o $@ $<

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJECTS)

fclean: clean
		rm -rf $(NAME)

re: fclean all
