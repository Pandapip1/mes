/* -*-comment-start: "//";comment-end:""-*-
 * GNU Mes --- Maxwell Equations of Software
 * Copyright © 2026 Gavin John <gavinnjohn@gmail.com>
 *
 * This file is part of GNU Mes.
 *
 * GNU Mes is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or (at
 * your option) any later version.
 *
 * GNU Mes is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with GNU Mes.  If not, see <http://www.gnu.org/licenses/>.
 */

#if SYSTEM_LIBC
#error "SYSTEM_LIBC not supported"
#endif

#include <mes/lib.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

char const *file_name = "realpath-test.file";
char const *link_name = "realpath-test.link";

int
fails_with (char const *name, int expected)
{
  char resolved[PATH_MAX];
  errno = 0;
  return realpath (name, resolved) == 0 && errno == expected;
}

int
main ()
{
  char cwd[PATH_MAX];
  char resolved[PATH_MAX];
  if (getcwd (cwd, PATH_MAX) == 0)
    return 1;
  if (realpath (".", resolved) == 0 || strcmp (resolved, cwd) != 0)
    return 2;
  if (!fails_with (0, EINVAL))
    return 3;

  int fd = open (file_name, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
  if (fd < 0)
    return 4;
  close (fd);
  int not_a_directory = fails_with ("realpath-test.file/..", ENOTDIR)
    && fails_with ("realpath-test.file/", ENOTDIR);
  unlink (file_name);
  if (!not_a_directory)
    return 5;

  char target[PATH_MAX + 1];
  size_t i;
  target[0] = '/';
  for (i = 1; i < PATH_MAX; i = i + 2)
    {
      target[i] = '.';
      target[i + 1] = '/';
    }
  target[PATH_MAX - 1] = 0;
  if (symlink (target, link_name) != 0)
    return 6;
  int longest = realpath (link_name, resolved) != 0 && strcmp (resolved, "/") == 0;
  unlink (link_name);
  if (!longest)
    return 7;

  target[PATH_MAX - 1] = '.';
  target[PATH_MAX] = 0;
  if (symlink (target, link_name) != 0)
    return 8;
  int too_long = fails_with (link_name, ENAMETOOLONG);
  unlink (link_name);
  if (!too_long)
    return 9;
  return 0;
}
