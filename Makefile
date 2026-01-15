NAME := philo

CC := cc
CFLAGS := -Wall -Wextra -Werror
INCLUDES := -Iinclude

# To inspect the code and thoroughly step through it.
ifdef DEBUG
	CFLAGS += -O0 -g3 -fno-omit-frame-pointer
endif

# Behavior closer to normal execution.
ifdef DEBUG_OPTIMIZED
	CFLAGS += -O2 -g
endif

# To look for issues. Least faithful to normal execution.
ifdef SAN
	CFLAGS += -O0 -g3 -fsanitize=address,undefined -fno-omit-frame-pointer
endif

RED := \033[31m
GREEN := \033[32m
YELLOW := \033[33m
BLUE := \033[36m
RESET_COLOR := \033[0m

SRC_DIR := src
OBJ_DIR := obj

SRC_FILES := $(notdir $(wildcard $(SRC_DIR)/*.c))

SRCS := $(addprefix $(SRC_DIR)/, $(SRC_FILES))
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:%.o=%.d)

all: $(NAME)

$(NAME): $(OBJS)
	@echo "${GREEN}[LINKING] Build $@ binary:${RESET_COLOR}"
	$(CC) $(CFLAGS) $(INCLUDES) $(OBJS) -o $@


$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

$(OBJ_DIR):
	@echo "${GREEN}Create $@ directory:${RESET_COLOR}"
	mkdir -p $@

debug:
	@echo "${BLUE}-> [DEBUG MODE] <-${RESET_COLOR}"
	$(MAKE) DEBUG=1

debug_opt:
	@echo "${BLUE}-> [DEBUG OPTIMIZED MODE] <-${RESET_COLOR}"
	$(MAKE) DEBUG_OPTIMIZED=1

san:
	@echo "${BLUE}-> [SANITIZE MODE] <-${RESET_COLOR}"
	$(MAKE) SAN=1

clean:
	@echo "${RED}clean:${RESET_COLOR}"
	rm -rf $(OBJ_DIR)

fclean: clean
	@echo "${RED}fclean:${RESET_COLOR}"
	rm -rf $(NAME)

re: fclean all

redebug: fclean debug

redebug_opt: fclean debug_opt

resan: fclean san

-include $(DEPS)

.PHONY:	all debug debug_opt san clean fclean re redebug redebug_opt resan
