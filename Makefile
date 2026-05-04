NAME := philo

CC := cc
CFLAGS := -Wall -Wextra -Werror

SRC_DIR := src
OBJ_DIR := obj

SRC_FILES := $(notdir $(wildcard $(SRC_DIR)/*.c))

SRCS := $(addprefix $(SRC_DIR)/, $(SRC_FILES))
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:%.o=%.d)

all: $(NAME)

$(NAME): $(OBJS)
	@echo "\033[1;32m[LINKING] Build $@ binary\033[m"
	$(CC) $(CFLAGS) $(OBJS) -o $@


$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

clean:
	@echo "\033[1;31mclean\033[m"
	rm -rf $(OBJ_DIR)

fclean: clean
	@echo "\033[1;31mfclean\033[m"
	rm -rf $(NAME)

re: fclean all

-include $(DEPS)

.PHONY:	all clean fclean re
