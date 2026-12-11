Name = pipex

Name_bonus = pipex_bonus	

CC = cc

CFLAGS = -Wall -Wextra -Werror

SRC = utils.c\
	utils2.c

SRC_B = bonus/file_handling_bonus.c\
		bonus/getting_path_bonus.c\
		bonus/handler_bonus.c\
		bonus/init_bonus.c\
		bonus/utls_bonus.c
		
OBJ = $(SRC:.c=.o)

OBJ_B = $(SRC_B:.c=.o)

MAIN = pipex.c

OBJ_MAIN = $(MAIN:.c=.o)

BMAIN = bonus/pipex_bonus.c

OBJ_BMAIN = $(BMAIN:.c=.o)

RM = rm -f

INC_B = bonus/pipex_bonus.h

INC = pipex.h

LIBFT_PATH = libft

libft = $(LIBFT_PATH)/libft.a

all : $(libft) $(Name) 

$(libft) :
	make -C $(LIBFT_PATH)

$(Name) : $(OBJ_MAIN) $(OBJ) $(libft) $(INC)
	$(CC) $(CFLAGS) $(OBJ) $(OBJ_MAIN) $(libft) -o $(Name)

bonus : $(Name_bonus)

$(Name_bonus) : $(OBJ_BMAIN) $(OBJ_B) $(libft) $(INC_B)
		$(CC) $(CFLAGS) $(OBJ_BMAIN) $(OBJ_B) $(libft) -o $(Name_bonus)

clean:
	$(RM) $(OBJ) $(OBJ_B) $(OBJ_MAIN) $(OBJ_BMAIN)
	make -C $(LIBFT_PATH) clean
fclean: clean
	$(RM) $(Name_bonus) $(Name)
	make -C $(LIBFT_PATH) fclean

re : fclean all

.PHONY : all clean fclean re bonus

.SECONDARY : $(OBJ) $(OBJ_B) $(OBJ_BMAIN) $(OBJ_MAIN)
