# SETTINGS

NAME = cub3D
CC = gcc
CFLAGS = -Wall -Wextra -Werror
MINILIB = includes/minilibx-linux/libmlx_Linux.a
M_FLAGS = -Lincludes/minilibx-linux -lmlx_Linux
INCLUDE = -I includes $(M_FLAGS) -L/usr/lib -Iincludes/minilibx-linux -lXext -lX11 -lm -lz
LIBFT_DIR = includes/libft
LIBFT = $(LIBFT_DIR)/libft.a

# FILES

SRC_DIR = srcs/
OBJ_DIR = obj/
SRC = srcs/main.c \
	srcs/parsing/init.c \
	srcs/parsing/map_validation.c \
	srcs/parsing/parsing.c \
	srcs/parsing/parsing_2.c \
	srcs/parsing/parsing_extract_config.c \
	srcs/parsing/parsing_utils.c \
	srcs/parsing/parsing_utils_2.c \
	srcs/parsing/parsing_utils_3.c \
	srcs/parsing/textures_addr.c \
	srcs/utils/cleaning.c \
	srcs/render/color.c \
	srcs/render/colors_2.c \
	srcs/render/draw.c \
	srcs/render/error.c \
	srcs/render/event.c \
	srcs/render/move.c \
	srcs/render/move_hlp.c \
	srcs/render/move_hlp_2.c \
	srcs/render/rotate.c \
	srcs/render/raycasting/ray_casting.c \
	srcs/render/raycasting/ray_casting_hlp.c \
	srcs/render/raycasting/ray_init.c \
	srcs/render/window/window.c

OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# RULES

all: $(NAME)

$(NAME): $(LIBFT) $(MINILIB) $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(LIBFT) $(INCLUDE)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR) bonus

$(MINILIB):
	make -C includes/minilibx-linux

$(OBJ_DIR)%.o:$(SRC_DIR)%.c | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@ $(INCLUDE)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -rf $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
.SILENT: all $(NAME) $(MINILIB) $(OBJ) $(OBJ_DIR) clean fclean re
