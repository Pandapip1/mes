/* -*-comment-start: "//";comment-end:""-*-
 * GNU Mes --- Maxwell Equations of Software
 * Copyright © 2018,2019 Jan (janneke) Nieuwenhuizen <janneke@gnu.org>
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
#include <signal.h>
#include <stdlib.h>

#define SHELL_SIGNAL_STATUS_BASE 128

void
abort (void)
{
  raise (SIGABRT);
#if !__M2__
  sigset_t set;
  signal (SIGABRT, SIG_DFL);
  sigemptyset (&set);
  sigaddset (&set, SIGABRT);
  sigprocmask (SIG_UNBLOCK, &set, 0);
  raise (SIGABRT);
#endif
  _exit (SHELL_SIGNAL_STATUS_BASE + SIGABRT);
}
