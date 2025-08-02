CC = gcc
CFLAGS = -Wall -Wextra -Werror -g3 -g
EXTRAFLAGS = -lreadline -lncurses
MLX_FLAGS = -Lmlx -lmlx -L/usr/lib/X11 -lXext -lX11

SRC = main.c renderenemy.c renderplayer.c setimage.c utils.c utils2.c
OBJ = $(SRC:.c=.o)
EXEC = so_long
LIBDIR = ftprint
LIBDIR2 = getnextline
LIB = libftprintf.a
LIB2 = getnextline.a
MLX_DIR = ./mlx
MLX_LIB = $(MLX_DIR)/libmlx_Linux.a

all: $(LIBDIR)/$(LIB) $(LIBDIR2)/$(LIB2) $(MLX_LIB) $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJ) $(MLX_FLAGS) $(LIB) $(LIB2) $(EXTRAFLAGS)

%.o: %.c	
	$(CC) $(CFLAGS) -I includes -Imlx -c $< -o $@

$(LIBDIR)/$(LIB):
	$(MAKE) -C $(LIBDIR)
	cp $(LIBDIR)/$(LIB) .

$(LIBDIR2)/$(LIB2):
	$(MAKE) -C $(LIBDIR2)
	cp $(LIBDIR2)/$(LIB2) .

clean:
	rm -f $(OBJ)
	$(MAKE) -C $(LIBDIR) clean
	$(MAKE) -C $(LIBDIR2) clean

fclean: clean
	rm -f $(EXEC) $(LIB)
	$(MAKE) -C $(LIBDIR) fclean
	$(MAKE) -C $(LIBDIR2) fclean

re: fclean all

.PHONY: all clean fclean re

