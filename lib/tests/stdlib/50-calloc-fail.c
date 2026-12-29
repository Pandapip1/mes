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
#include <stdint.h>
#include <stdlib.h>

int
main ()
{
  if (calloc (1, SIZE_MAX) != 0)
    return 1;
  if (calloc (SIZE_MAX, 2) != 0)
    return 2;
  size_t nmemb = 2;
  size_t size = 3;
  char *p = calloc (nmemb, size);
  if (p == 0)
    return 3;
  size_t i;
  for (i = 0; i < nmemb * size; i = i + 1)
    if (p[i] != 0)
      return 4;
  return 0;
}
