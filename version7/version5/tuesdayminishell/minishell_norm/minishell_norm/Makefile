CC = gcc
CFLAGS = -Wall -Wextra -Werror -g3 -g
EXTRAFLAGS = -lreadline -lncurses
 
SRC = main.c \
		buildtree/buildtree.c \
		buildtree/buildtree2.c \
		buildtree/buildtree3.c \
		buildtree/buildtree4.c \
		builtins/cd.c \
		builtins/cd1.c \
		builtins/export.c \
		builtins/export1.c \
		builtins/pwd.c \
		builtins/echo.c \
		builtins/env.c \
		execution/execution1.c \
		execution/execution.c \
		expand/expand.c

OBJ = $(SRC:.c=.o)
EXEC = minishell
LIBDIR = ftprint
LIBDIR1 = libft
LIBDIR2 = getnextline
LIB = libftprintf.a
LIB1 = libft.a
LIB2 = getnextline.a


all: $(LIBDIR)/$(LIB) $(LIBDIR2)/$(LIB2) $(LIBDIR1)/$(LIB1) $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJ)  $(LIB) $(LIB1) $(LIB2) $(EXTRAFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -I includes -c $< -o $@

$(LIBDIR)/$(LIB):
	$(MAKE) -C $(LIBDIR)
	cp $(LIBDIR)/$(LIB) .

$(LIBDIR1)/$(LIB1):
	$(MAKE) -C $(LIBDIR1)
	cp $(LIBDIR1)/$(LIB1) .

$(LIBDIR2)/$(LIB2):
	$(MAKE) -C $(LIBDIR2)
	cp $(LIBDIR2)/$(LIB2) .

clean:
	rm -f $(OBJ)
	$(MAKE) -C $(LIBDIR) clean
	$(MAKE) -C $(LIBDIR1) clean
	$(MAKE) -C $(LIBDIR2) clean

fclean: clean
	rm -f $(EXEC) $(LIB)
	$(MAKE) -C $(LIBDIR) fclean
	$(MAKE) -C $(LIBDIR1) fclean
	$(MAKE) -C $(LIBDIR2) fclean

re: fclean all

.PHONY: all clean fclean re

