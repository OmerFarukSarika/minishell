#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

#include "../minishell.h"

static int	determine_fd_of_nodes_for_redirection(t_minishell *mini, t_token *cmd,
		int fd_input, int fd_output)
{
	int		status;
	t_token	*temp;

	status = 0;
	while (cmd)
	{
		while (cmd && cmd->type != PIPE)
		{
			if (cmd->type == CREAT_FILE)
				status = safe_open(cmd, &fd_output, CREAT_FILE);
			else if (cmd->type == CREAT_APPEND_FILE)
				status = safe_open(cmd, &fd_output, CREAT_APPEND_FILE);
			else if (cmd->type == EXISTS_FILE)
				status = safe_open(cmd, &fd_input, EXISTS_FILE);
			else if (cmd->type == D_LESS)
				fd_input = cmd->fd_input;
			else if (cmd->type == CMD)
				//? cmd ' nin yakalandığı ve ona göre fd lerinin ayarlanmasını istediğim yer
				temp = cmd;
			if (status == -1)
				return (-1);
			cmd = cmd->next;
		}
	}
	temp->fd_input = fd_input;
	temp->fd_output = fd_output;
	return (status);
}

int	main(void)
{
	int	fd;

	fd = open("non_existent_file.txt", O_RDONLY);
	if (fd == -1)
	{
		perror("Error opening file");
		return (-1); //! burada olması gereken
	}
	else
	{
		// Dosya açıldıysa, kapatalım
		close(fd);
	}
	printf("burada\n");
	return (0);
}
