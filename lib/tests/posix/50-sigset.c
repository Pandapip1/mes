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
#include <signal.h>
#include <string.h>

int
main ()
{
  sigset_t empty;
  sigset_t set;
  memset (&empty, 1, sizeof (sigset_t));
  sigemptyset (&empty);
  sigemptyset (&set);
  if (memcmp (&set, &empty, sizeof (sigset_t)) != 0)
    return 1;
  if (sigaddset (&set, SIGABRT) != 0)
    return 2;
  if (memcmp (&set, &empty, sizeof (sigset_t)) == 0)
    return 3;
  if (sigdelset (&set, SIGABRT) != 0)
    return 4;
  if (memcmp (&set, &empty, sizeof (sigset_t)) != 0)
    return 5;
  errno = 0;
  if (sigaddset (&set, 0) != -1 || errno != EINVAL)
    return 6;
  return 0;
}
