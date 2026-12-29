/* -*-comment-start: "//";comment-end:""-*-
 * GNU Mes --- Maxwell Equations of Software
 * Copyright © 2017,2018,2019 Jan (janneke) Nieuwenhuizen <janneke@gnu.org>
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

#include <setjmp.h>

asm (".global longjmp\n\t"
     ".type longjmp, @function\n\t"
     "longjmp:\n\t"
     "mov 0x00(%rdi),%rbx\n\t"
     "mov 0x08(%rdi),%rbp\n\t"
     "mov 0x10(%rdi),%r12\n\t"
     "mov 0x18(%rdi),%r13\n\t"
     "mov 0x20(%rdi),%r14\n\t"
     "mov 0x28(%rdi),%r15\n\t"
     "mov 0x30(%rdi),%rsp\n\t"
     "xor %eax,%eax\n\t"
     "test %esi,%esi\n\t"
     "sete %al\n\t"
     "add %esi,%eax\n\t"
     "jmp *0x38(%rdi)\n\t");

asm (".global setjmp\n\t"
     ".type setjmp, @function\n\t"
     "setjmp:\n\t"
     "mov %rbx,0x00(%rdi)\n\t"
     "mov %rbp,0x08(%rdi)\n\t"
     "mov %r12,0x10(%rdi)\n\t"
     "mov %r13,0x18(%rdi)\n\t"
     "mov %r14,0x20(%rdi)\n\t"
     "mov %r15,0x28(%rdi)\n\t"
     "lea 0x08(%rsp),%rdx\n\t"
     "mov %rdx,0x30(%rdi)\n\t"
     "mov (%rsp),%rdx\n\t"
     "mov %rdx,0x38(%rdi)\n\t"
     "xor %eax,%eax\n\t"
     "ret\n\t");
