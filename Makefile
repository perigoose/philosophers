NAME := philo

SRC_DIR := src
OBJ_DIR := obj

CFLAGS := -Wall -Wextra -Werror -std=c99 -pthread
CPPFLAGS := -Iinclude -MMD -MP -D_POSIX_C_SOURCE=200809L
LDFLAGS := -pthread

ifeq ($(DEBUG),1)
	CFLAGS += -g3
endif

ifeq ($(TSAN),1)
	CFLAGS += -g -fsanitize=thread
	LDFLAGS += -fsanitize=thread
endif

# Quiet by default, `make V=1` prints full commands
ifeq ($(V),1)
	Q :=
else
	Q := @
endif

SRCS := $(sort $(shell find $(SRC_DIR) -name '*.c'))
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS)
	@printf '  %-6s %s\n' LD $@
	$(Q)$(CC) $(LDFLAGS) $(OBJS) $(LDLIBS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@printf '  %-6s %s\n' CC $<
	$(Q)$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	@printf '  %-6s %s\n' RM '$(OBJ_DIR) $(NAME)'
	$(Q)$(RM) -r $(OBJ_DIR) $(NAME)

-include $(DEPS)

.PHONY: all clean
