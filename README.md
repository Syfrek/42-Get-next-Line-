*This activity has been created as part of the 42 curriculum by racornu.*

# Get Next Line

## Description

Get Next Line is a C function that reads one line at a time from a file descriptor.
The function keeps unread data between calls, so repeated calls return the following
lines of the file until the end of the file.

The project is implemented without `libft`, `lseek()`, or global variables.

## Instructions

Compile the mandatory files with:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

The project must also compile without `-D BUFFER_SIZE`:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c
```

The `BUFFER_SIZE` value can be changed to test short or long lines.

Example test program:

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	while ((line = get_next_line(fd)))
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```

Compile it with:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c \
	get_next_line_utils.c main.c -o gnl_test
./gnl_test
```

## Algorithm

`get_next_line()` uses a static array to remember one reserve of text for
each file descriptor.

1. `read_and_save()` reads at most `BUFFER_SIZE` bytes and joins the new data
   with the reserve for the requested file descriptor.
2. `join_buffer()` joins the new read data with the reserve.
3. Reading continues until a newline is found or the end of the file is reached.
4. `extract_line()` copies the first line, including `'\n'` when it exists.
5. `clean_stash()` removes the returned line from the reserve and keeps only
   the text that remains for the next call.
6. The reserve is removed when the file reaches EOF or an error occurs.

## Resources

- `read()` manual: `man 2 read`
- `malloc()` manual: `man 3 malloc`
- C static variables:
  https://en.wikipedia.org/wiki/Static_variable
- 42 Get Next Line subject