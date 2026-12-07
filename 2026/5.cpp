#include <iostream>
#include <queue>
#include <set>
#include <vector>
#include <numeric>

class button {
    public:
        virtual void press(int& res) = 0;
        virtual ~button() = default;
};

// [A]
class con : public button {
    int A = 0;

    public:
        con(int A) : A(A) {}
        void press(int& res) {
            res *= 10;
            res += A;
        }
};

// [*A]
class m : public button {
    int A = 0;

    public:
        m(int A) : A(A) {}
        void press(int& res) {
            res *= A;
        }
};

// [/A]
class d : public button {
    int A = 0;

    public:
        d(int A) : A(A) {}
        void press(int& res) {
            res /= A;
        }
};

// [A->B]
class r : public button {
    int A = 0;
    int B = 0;

    public:
        r(int A, int B) : A(A), B(B) {}

        void press(int& res) {
            int temp = res;
            int i = 1;
            int diff = B - A;
            
            do {
                int digit = temp % 10;

                if (digit == A) {
                    res += diff * i;
                }

                temp /= 10;
                i *= 10;

            } while (temp > 0);
        }
};

class oct : public button {
    public: 
    void press(int& res) {
        int q = res;
        int octal = 0;
        int i = 1;
      
        while (q != 0) {
            octal += (q % 8) * i;
            q /= 8;
            i *= 10;
        }

        res = octal;
    }
};

class bksp : public button {
    public: 
    void press(int& res) {
        res /= 10;
    }
};

void dfs(const std::vector<button*>& btns, std::set<int>& nums, int res, int depth) {
    if (depth == 0) return;

    for (button* btn: btns) {
        int next = res;
        btn->press(next);

        nums.insert(next);
        dfs(btns, nums, next, depth-1);
    }
}

int part1(const std::vector<button*>& btns) {
    std::set<int> nums;
    
    dfs(btns, nums, 0, 3);

    return std::accumulate(nums.begin(), nums.end(), 0);
}

int part2(const std::vector<button*> btns) {
    std::set<int> nums = {0}; // visited
    std::queue<int> q;
    q.push(0);

    while (!q.empty()) {
        int top = q.front();
        q.pop();

        // std::cout << top << "\n";
        for (button* btn : btns) {
            int next = top;
            btn->press(next);
            
            if (nums.find(next) != nums.end()) continue;
            if (next / 10000 > 0) continue;

            q.push(next);
            nums.insert(next);
        }
    }

    return std::accumulate(nums.begin(), nums.end(), 0);
}

int main() {
    std::string line;

    std::getline(std::cin, line);

    int curr = 0;

    std::vector<button*> btns;
    while (curr < line.size()) {
        char c = line[curr++];

        if (c != '[') continue; 

        c = line[curr++];

        switch(c) {
            case 'b':
                btns.push_back(new bksp());
                break;
            case 'o':
                btns.push_back(new oct());
                break;
            case '*':
                btns.push_back(new m(line[curr++] - '0'));
                break;
            case '/':
                btns.push_back(new d(line[curr++] - '0'));
                break;
            default:
                if (c >= '0' && c <= '9') {
                    if (curr + 2 < line.size() && line[curr] == '-' && line[curr+1] == '>') {
                        curr += 2;
                        btns.push_back(new r(c - '0', line[curr++] - '0'));
                    } else {
                        btns.push_back(new con(c - '0')); 
                    }
                }
                break;
        }
    }

    // got correct answer: 14771   
    // stopwatch: 01:36:36
    std::cout << "part 1: " << part1(btns) << "\n";

    // got correct answer: 43203833   
    // stopwatch: 01:47:17 
    std::cout << "part 2: " << part2(btns) << "\n";

    for (button* b : btns) {
        delete b;
    }
    
    return 0;
}

/* Reflections
 *
 * Part 1
 *
 * This took way longer than expected mainly because I wanted to be fancy and generalized.
 * Woah can you look at that, I don't even learn from my takeaways.
 * I really built a parser to parse the different buttons from the given input...
 *
 * I am currently in finals period of term. 
 * But I am still stubborn to try to do these problems...
 * That's why I used chat to essentially fix my bugs, I was getting impatient with the implementation.
 *
 * Anyways, using what I learn from the book Crafting Interpreters, I wanted to create different button classes.
 * Using polymorphism, we can easily test different combinations of button presses on the digits of the microwave.
 * First create the different types of buttons.
 * Then create a parser that will parse the input and create those different buttons. (used chat to fix my bugs)
 * Then use dfs to explore all the nums at a depth of 3. (used chat to ask what is the best way to multiplication combinations: dfs)
 * In total that's 9^3 operations (9 buttons, 3 presses).
 *
 * Part 2
 *
 * I didn't do part 2 right after part 1.
 * In fact I needed to finish an assignment (ece 207).
 * Thus, I had some time to think about this while I was sleeping.
 * It is only when I was walking to the gym the next day did I think about a graph like structure.
 * What if every time I press a button starting from 0, I check if the result is already a number I have produced.
 * If yes, then I try another button.
 * If not, then I create a new node for it, and mark it as visited.
 * Then from the created node, I perform the same logic seeing if from this node, I make new unique nodes.
 * In the end, all my unique numbers are the node.
 *
 * This graph intuition lead me to use a queue.
 * Starting with 0, I press a button.
 * If the result is in our visited set or is longer than 4 digits, then we don't push to the queue neither do we push to our visted nums.
 * If the result is not in our visited set, then I push it to the queue as a node that we will have to expand upon.
 *
 * Do this until the queue is empty.
 *
 * Takeaways
 *
 * Not sure if I should stop and focus on midterm instead of this.
 * Use dfs to explore different possible combinations.
 * Use queue to explore different possible combinations.
 * I feel like to get more gigabrain, I need to have the habit to use queues, dfs, and more complex algorithm and data structure instead of just using loops, and simple brute force.
 * 
 * */
