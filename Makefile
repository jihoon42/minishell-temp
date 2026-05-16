NAME = minishell

CC = cc
CFLAGS = -Wall -Wextra -Werror
CFLAGS += -I/opt/homebrew/opt/readline/include
LDFLAGS = -L/opt/homebrew/opt/readline/lib -lreadline
LIBFT = libft/libft.a

SRCS = main.c \
       init.c \
       lexer.c \
       lexer_utils.c \
       lexer_word.c \
       parser.c \
       parser_utils.c \
       parser_cmd.c \
       expander.c \
       expander_var.c \
       expander_quotes.c \
       executor.c \
       exec_cmd.c \
       exec_pipe.c \
       exec_redir.c \
       exec_heredoc.c \
       exec_path.c \
       exec_utils.c \
       signals.c \
       terminal.c \
       builtin_echo.c \
       builtin_cd.c \
       builtin_pwd.c \
       builtin_env.c \
       builtin_export.c \
       builtin_unset.c \
       builtin_exit.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(LIBFT):
	make -C libft

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME) $(LDFLAGS)

%.o: %.c minishell.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	make -C libft clean
	rm -f $(OBJS)

fclean: clean
	make -C libft fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
