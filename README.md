# My Honest Thoughts on Every Single Problem

Should be pretty obvious, but **spoilers to all solutions below**! Read after solving.

### Day 1
Pretty free. I actually forgot to snipe the problem as it was released on midnight. I think my idea (extract pairs from a frequency map, then sort them) seemed odd at the time for a first-instinct approach, but it makes more sense now.

### Day 2
Also pretty free. I found a cool trick to do part 2 after I spedrun it: first sort the string in "rvbgyo" order, then take 6 * (length) - "roygbv".index_of(last_letter). This works because each time the letter changes, it goes forward six steps and back some number of them (but the total back steps never exceeds six). Saving those back steps for the end gives the above formula. <p> As an example, the arrangement "rvo" goes forward 6, 5, and 2 steps for a total of 6 * 3 - 5 = 13. The back steps are "r" - "v" = 1 and "v" - "o" = 4; adding those means a total of "r" - "o" = 5 back steps were saved.

### Day 3
First problem that had me actually think on part 2, so good job. I'm something of a linear algebra nerd, so the realization that I could pick a vector, rotate it 90 degrees, and add both vectors to generate all four points of a square didn't take too long to come up with. I thought I overcounted by a factor of 8, but testing sample made me realize that this overcounts by 4 (one hit for every vertex on a square, not two).

### Day 4
Part 1 was easy; the naive idea is just to check every length until one of them works. Part 2 was just disappointment - there was no actual twist. I got it in less than five minutes.

### Day 5
I realized right about now that using only C++ was going to be painful. The implementation was just really long for today, but parts 1 and 2 were both straightforward: just initialize a queue and generate every number that fits the respective conditions in each.

### Day 6
This day's puzzle was cool because I got to use linear algebra again! Any time that you see a triangle of given points, treating it as two vectors is a nice trick. That makes the process for this problem easy: (1) shift ID 1 to the origin, (2) apply an inverse matrix to get ID 2 to {1, 0} and ID 3 to {0, 1}, (3) apply a second matrix to correct both vectors ID 1 --> ID 2 and ID 1 --> ID 3, and (4) shift ID 1 to its correct spot. 

### Day 7
Part 1 was very doable even though my implementation used the naive idea of treating each dependency as one-way. Part 2 was not feasible with my strategy, though. <p> I genuinely thought for the longest time that my solution would work; I'd just make the dependencies go both ways and iron out any remaining cases. Unfortunately, the longer I thought about it, the more I realized that there were likely an uncountable number of edge cases, each combining a set of dependencies in a non-obvious way to extract several sets of coordinates at once. I gave in and used Z3 to get the answer for "X".

### Day 8
Part 1 was pretty straightforward naively, and I had ideas to solve Part 2 using some recursion, but it didn't pan out because my implementation was wrong somewhere. I ultimately gave up on doing full recursion and resorted to precomputation + 1 level of recursion to get the answer. I'm not thrilled with my solution, but it is what it is.

### Day 9
Part 1 wasn't too bad, but my implementation was really wonky on my first pass - a second pass made it significantly more readable. <p> Part 2 was AWESOME. I got to uncork the greatest tech of all time to solve it. Other friends were even telling me that I was insane for how much code I wrote by hand for it, but I did it for the love of the game. **It's the single solution that I'm most proud of this AoC cycle.**

### Day 10
Part 1 was standard BFS, so that was chill. I had many ideas bouncing back and forth for Part 2, but quite literally nothing worked for days. Either it was so slow that it wouldn't run or it would be outright wrong, overshooting the answer by a mile. That's when a friend helped me with my A* implementation. <p> First, he told me that the correct heuristic was the sum of the current move count and the maximum distance from any robot to its shelter. I was just using the latter, and not even the maximum - I was using the sum of distances instead. Second, he told me that I should use a priority queue, but I was being stubborn and used a sorted set instead. This came back to bite me, as he figured out that changing it to a multiset would fix the remaining bug. (That one's on me. I could not have anticipated that...) Changing both of those things finally solved the problem.

### Day 11
Part 1 was easy, and part 2 was not fun to implement. I had the idea of just going backwards from the end... then my computer decided to become a potato and brick my progress halfway. I was stuck for a few days until a friend told me he noticed that sections of the answer list were contiguous stretches of numbers. That's when I got the idea to use my apply() function on every number from -1e16 to 1e16, all at once. Of course, that's not possible, so to speed up computation, I only kept track of intervals that behaved the same way through all conditions and how many times each interval occurred. **Surprisingly, this solution was shorter than my Day 9 one even though it felt more complicated.**

### Day 12
I bummed for a bit before solving Day 12, mainly because I was done with exams and immediately locked out. I went back to it after a few days, and for the life of me I could not figure out what was wrong - I found the center edge trick and implemented my recursion right two separate times. Then I got a hint from a friend. <p> I misread the question and made an off by one error. 💀

# README

### Day 7

You'll need to install Z3, then run the following commands in Linux to obtain the answers to both parts. (If you have Windows, install WSL first.)

```
g++ {file_path}.cpp \
    -I"$HOME/projects/libz3/src/api/c++" \
    -I"$HOME/projects/libz3/src/api" \
    -L"$HOME/projects/libz3/build" \
    -lz3 \
    -o {file_path}
{file_path}
```
