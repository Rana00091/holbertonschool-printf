# Can AI review C code? Testing an AI reviewer on my _printf
 
## 1. Introduction
 
For a simple project like this one, I think I can use AI to help me identify the issues in my code. It pointed at a bug in a part I wrote, and testing showed me that the bug was real. But some of its first suggestions were too advanced for a beginner like me.
 
The project is `_printf`, our own small version of C's `printf`. I built it with my teammate at Holberton School ([code on GitHub](https://github.com/Rana00091/holbertonschool-printf)). I worked on the main `_printf` function with the `switch`, `_putchar`, the binary function and the recursive number function. My teammate worked on octal, hex, unsigned and string.
 
The AI reviewed the whole code. The reviewer was Claude Opus 5.5. Claude also suggested the tests and helped me write this post.
 
## 2. Focus area: output buffering and write optimization
 
I chose this area because all our output depends on one small idea, and you can see it in my `_putchar`:
 
```c
return (write(1, &c, 1));
```
 
It writes one character each time. So if we print 5 characters, we call `write` 5 times. A buffer works differently: it collects the characters first, then writes them together. This matters in `printf` because it changes the performance and the order of the output.
 
## 3. AI prompt
 
The reviewer could open the source files, README and tests. It did not have the flowchart, and it was told to read only. This is the exact prompt:
 
```text
You are acting as a code reviewer for a complete C project: a custom implementation of printf called _printf, written for a Holberton School assignment.
 
The complete codebase is in /home/claude/work/review_copy (main.h, all .c files, README.md and the tests folder). Read every file before you answer. Review by reading only: do not compile, run or test anything, and do not look anywhere else.
 
Project constraints you must respect:
- Compiled with gcc -Wall -Werror -Wextra -pedantic -std=gnu89
- Only write, malloc, free, va_start, va_end, va_copy and va_arg may be used
- No global variables, at most 5 functions per file, Betty coding style
- Required conversions are %c %s %% %d %i; %b %u %o %x %X are optional extras
- Flags, field width, precision and length modifiers are not required
 
Give feedback under each of these headings:
1. Code structure and readability
2. Logical correctness
3. Memory safety and low-level concerns
4. Edge cases and undefined behavior
5. Efficiency and architectural decisions
 
For every point: name the file and function, explain the technical reason, give a concrete input or condition that triggers it, rate its severity (high, medium, low), and say how confident you are. Separate real defects from matters of style, and separate what the C standard requires from what glibc happens to do.
 
Do not rewrite the code, do not optimize it, and do not provide fixed versions. I want a review only.
 
Number every point. Return the full review as your final answer.
```
 
## 4. Summary of AI feedback
 
The AI gave 26 points, and none of them was high severity. These were the main ones:
 
- **Output:** we make one `write` call for every character. This is slow, but fine for this project.
- **Errors:** `%s` ignores a failed write, and an unknown specifier like `%!` can hide one.
- **Memory:** no leaks, because we never use `malloc`.
- **Structure:** the `_printf` function is too long.
- **Tests:** our old test file never calls `_printf` itself.
 
## 5. Critical evaluation
 
I sorted the 26 points like this:
 
- **Correct and useful:** 15
- **Correct but minor or generic:** 7
- **Incomplete or misleading:** 2
- **Not verified, because I did not run the Betty style checker:** 2
- **Unsafe advice:** 0
 
### How I tested
 
All my testing is in the [rana_testing folder on GitHub](https://github.com/Rana00091/holbertonschool-printf/tree/main/rana_testing). This is the command I used, and I only changed the name of the test file:
 
```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format -I. *.c rana_testing/fail_test.c -o rana_testing/fail_test
./rana_testing/fail_test
```
 
### Test 1: one write for every character
 
The AI said our code calls `write` once for every character. To check it, I used a test that counts the calls for the 5 characters of `ours\n`:
 
```text
Without buffer: 5 calls
With buffer: 1 calls
```
 
So the AI was right.
 
### Test 2: the order of the output
 
I called the real `printf` first, then ours:
 
```c
printf("real\n");
_printf("ours\n");
```
 
On the screen, `real` came first. In a file, `ours` came first. The real `printf` kept its text in a buffer until the end, and ours was written immediately.
 
### Test 3: what happens when writing fails
 
This was the most useful test for me. It makes `write` fail on purpose. I saved the output before the fix in `fail_test_output.txt`:
 
```text
Number returned -1
String returned 5
Unknown returned 0
```
 
All three should return -1, so the test showed two bugs. The one in my part was in the `default` case:
 
```c
/* bug */
printed = _putchar('%');
if (printed != -1)
	printed += _putchar(*format);
break;
```
 
If the second `_putchar` fails, it returns -1. Then 1 + (-1) is 0, and my code thinks everything is fine.
 
### The only change I made
 
After the review, I fixed this part in `_printf.c`:
 
```c
/* fixed */
printed = _putchar('%');
if (printed != -1)
{
	if (_putchar(*format) == -1)
		printed = -1;
	else
		printed = 2;
}
break;
```
 
Now it returns -1 when the write fails. The `%s` bug is still there. It is in `print_string.c`, which ignores the -1 from `_putchar`.
 
### How a buffer can improve performance
 
We can create one buffer inside `_printf` and let every function add its characters to it. We write it when it is full, and again before the function returns. This means fewer `write` calls, so it is faster. But it is harder: if we forget the last write, some text is lost. The AI did not explain this part in its review. For our small project, the simple way is fine.
 
### Where I disagree with the AI
 
**It contradicted itself.** It said our design finds errors immediately, but it also said `%s` ignores them. My test showed that `%s` returned 5 when nothing was printed.
 
**It also missed something.** If the program reading our output closes early, a signal called `SIGPIPE` can stop our program. The AI did not mention it.
 
## 6. Reflection on AI as a reviewer
 
**What was helpful.** The AI suggested code to test, pointed at the issue and explained it simply. For me, it was a good guide.
 
**What was not helpful.** Its first suggestion was to test with 5 million characters. For me, that felt nearly impossible on a simple laptop. Then it gave me "easy" tests, but they were still too advanced for a beginner. One of them needed a tool called `strace`, which did not work on my machine. I had to ask for something simpler more than once.
 
**The risk.** The AI sounds sure about everything, even when it misses something. In C, a small mistake can stay hidden, like my 1 + (-1). If I only read the review and did not test, I would not know which points were real.
 
## 7. Conclusion
 
For a simple project like this, yes, I would use AI to help me find issues in my code. But I would not trust it alone. I would ask it to explain, then test it myself.
 
For bigger systems code, where a mistake can be dangerous, an experienced person should review it too.
 
The AI showed me where to look. The testing showed me what was true.
 
