# Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -Werror

# Executable name
NAME = fdf

# Source files
LIBFT_SRCS = libft/stoi.c libft/char_is_in_str.c libft/stoi_base.c libft/put_str_endl.c libft/max.c \
	libft/str_len.c libft/min.c libft/is_digit.c libft/put_str.c libft/split.c

GNL_SRCS = get_next_line_lib/get_next_line.c get_next_line_lib/get_next_line_utils.c 

FDF_SRCS = main.c sources/utils_parse_map.c sources/utils_general.c sources/utils_draw_map.c \
	sources/utils_3d_adjustments.c sources/utils_draw_map2.c sources/utils_draw_map3.c sources/utils_draw_map4.c \
	sources/utils_control_management.c sources/utils_checking.c sources/utils_control_management2.c \
	sources/utils_init_fdf.c

# All sources
SRCS = $(FDF_SRCS) $(GNL_SRCS) $(LIBFT_SRCS)
OBJCS = ${SRCS:.c=.o}

# Bonus sources
FDF_BSRCS = main.c sources/utils_parse_map.c sources/utils_general.c bonus/utils_draw_map_bonus.c \
	sources/utils_3d_adjustments.c sources/utils_draw_map2.c sources/utils_draw_map3.c bonus/utils_draw_map4_bonus.c \
	bonus/utils_control_management_bonus.c sources/utils_checking.c sources/utils_control_management2.c \
	sources/utils_init_fdf.c

BSRCS = $(FDF_BSRCS) $(GNL_SRCS) $(LIBFT_SRCS)
BOBJCS = ${BSRCS:.c=.o}

# Linux MiniLibX linking (adjust path to mlx_linux if needed)
MLX_FLAGS = -Lminilibx-linux -lmlx_Linux -L/usr/lib -lXext -lX11 -lm -lz

# Compile rule
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Targets
all: $(NAME)

$(NAME): $(OBJCS)
	@$(CC) $(OBJCS) $(MLX_FLAGS) -o $(NAME)
	@echo "✅ Build successful!"

bonus: $(BOBJCS)
	@$(CC) $(BOBJCS) $(MLX_FLAGS) -o fdf_bonus
	@echo "✅ Bonus build successful!"

clean:
	@rm -f $(OBJCS) $(BOBJCS)

fclean: clean
	@rm -f $(NAME) fdf_bonus

re: fclean all
