NAME := philo

CC := cc
CFLAGS := -Wall -Wextra -Werror
INCLUDES := -Iinclude

ifdef DEBUG
	CFLAGS += -O0 -g3 -fno-omit-frame-pointer
endif

SRC_DIR := src
OBJ_DIR := obj

SRC_FILES :=	actions.c \
				cleanup.c \
				init.c \
				main.c \
				monitor.c \
				mutex_utils.c \
				parse.c \
				routine.c \
				simulation.c \
				utils.c

SRCS := $(addprefix $(SRC_DIR)/, $(SRC_FILES))
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:%.o=%.d)

all: $(NAME)

$(NAME): $(OBJS)
	@printf "\033[1;32m[LINKING] Build %s binary \033[m\n" "$@"
	$(CC) $(CFLAGS) $(OBJS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

debug:
	@printf "\033[1;7;36m-> [DEBUG MODE] <-\033[m\n"
	$(MAKE) DEBUG=1

clean:
	@printf "\033[1;31mclean\033[m\n"
	rm -rf $(OBJ_DIR)

fclean: clean
	@printf "\033[1;31mfclean\033[m\n"
	rm -rf $(NAME)

re: fclean all

redebug: fclean debug

-include $(DEPS)

.PHONY:	all debug clean fclean re redebug
