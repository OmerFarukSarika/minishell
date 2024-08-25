NAME = minishell
CC = gcc
CFLAGS = -g -Wall -Wextra -Werror
LIBS = -lreadline
LIBFT_PATH = libft
LIBFT = $(LIBFT_PATH)/libft.a

SRCS		=	main.c	\
				ALLOCATION/list_creating.c \
				ALLOCATION/get_function.c \
				ALLOCATION/allocation.c \
				ALLOCATION/allocation_env.c \
				ALLOCATION/my_strdup.c \
				ALLOCATION/my_strjoin.c \
				BUILTIN/builtin.c \
				BUILTIN/cd.c \
				BUILTIN/echo.c \
				BUILTIN/env.c \
				BUILTIN/exit.c \
				BUILTIN/export.c \
				BUILTIN/export_utils.c \
				BUILTIN/export_utils2.c \
				BUILTIN/pwd.c \
				BUILTIN/unset.c \
				FINISH/finish.c \
				FINISH/finish2.c \
				FINISH/error.c \
				FINISH/fd_close.c \
				LEXER/check_utils.c \
				LEXER/check.c \
				LEXER/edit_list.c \
				LEXER/lexer_utils.c \
				LEXER/lexer.c \
				LEXER/token_check.c \
				EXPANDER/expander.c\
				EXPANDER/expander_utils.c\
				EXPANDER/special_parameters.c\
				PARSER/parser.c \
				PARSER/pipe_cmds_analyzer.c \
				PARSER/fd_set_pipe.c \
				PARSER/fd_set_redirection.c \
				EXECUTOR/executor.c \
				EXECUTOR/heredoc.c \
				EXECUTOR/analyze_code_type.c \
				EXECUTOR/exec_prepare.c \
				EXECUTOR/find_path_cmd.c \
				EXECUTOR/executor_management.c \
				EXECUTOR/single_cmd_executor.c \
				SIGNAL/signal.c \




OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	@make -C $(LIBFT_PATH)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LIBS) -o $(NAME)
	@echo "\033[0;32mMinishell created\033[0;38m...\033[0m"

$(OBJ_DIR)/%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "\033[0;38mCompiling \033[0;37m$<\033[0;38m...\033[0m"

clean:
	@make -C $(LIBFT_PATH) clean
	@rm -f $(OBJS)
	@echo "\033[0;38mCleaning \033[0;37m$(NAME)\033[0;38m...\033[0m"

fclean: clean
	@make -C $(LIBFT_PATH) fclean
	@rm -f $(NAME)
	@echo "\033[0;38mDeleting \033[0;37m$(NAME)\033[0;38m...\033[0m"

re: fclean all

f: fclean

c : clean

PHONY: all clean fclean re f c
