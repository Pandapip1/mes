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

#include <mes/lib.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

char *
realpath (char const *name, char *resolved)
{
  char path[PATH_MAX];
  char rest[PATH_MAX];
  char target[PATH_MAX];
  int links = 0;

  if (name == 0)
    {
      errno = EINVAL;
      return 0;
    }
  if (name[0] == 0)
    {
      errno = ENOENT;
      return 0;
    }
  if (strlen (name) >= PATH_MAX)
    {
      errno = ENAMETOOLONG;
      return 0;
    }
  strcpy (rest, name);
  if (name[0] == '/')
    strcpy (path, "/");
  else if (getcwd (path, PATH_MAX) == 0)
    return 0;

  char *p = rest;
  while (*p != 0)
    {
      while (*p == '/')
        p = p + 1;
      if (*p == 0)
        break;
      char *end = p;
      while (*end != 0 && *end != '/')
        end = end + 1;
      size_t length = end - p;
      size_t base = strlen (path);

      if (length == 1 && p[0] == '.')
        {
          p = end;
          continue;
        }
      if (length == 2 && p[0] == '.' && p[1] == '.')
        {
          size_t parent = base;
          while (parent > 1 && path[parent - 1] != '/')
            parent = parent - 1;
          if (parent > 1)
            parent = parent - 1;
          path[parent] = 0;
          p = end;
          continue;
        }

      size_t start = base;
      if (path[base - 1] != '/')
        start = base + 1;
      if (start + length >= PATH_MAX)
        {
          errno = ENAMETOOLONG;
          return 0;
        }
      path[base] = '/';
      memcpy (path + start, p, length);
      path[start + length] = 0;

      ssize_t size = readlink (path, target, PATH_MAX);
      if (size < 0)
        {
          if (errno != EINVAL)
            return 0;
          if (*end == '/')
            {
              struct stat buf;
              if (stat (path, &buf) != 0)
                return 0;
              if (!S_ISDIR (buf.st_mode))
                {
                  errno = ENOTDIR;
                  return 0;
                }
            }
          p = end;
          continue;
        }
      if (size == PATH_MAX)
        {
          errno = ENAMETOOLONG;
          return 0;
        }

      links = links + 1;
      if (links > SYMLOOP_MAX)
        {
          errno = ELOOP;
          return 0;
        }
      size_t rest_length = strlen (end);
      if (size + rest_length >= PATH_MAX)
        {
          errno = ENAMETOOLONG;
          return 0;
        }
      memcpy (target + size, end, rest_length + 1);
      strcpy (rest, target);
      p = rest;
      if (target[0] == '/')
        strcpy (path, "/");
      else
        path[base] = 0;
    }

  if (resolved == 0)
    resolved = malloc (strlen (path) + 1);
  if (resolved == 0)
    return 0;
  return strcpy (resolved, path);
}
