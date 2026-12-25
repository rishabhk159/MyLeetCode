
class Solution {
public:
    int flipLights(int n, int presses) {
        n = min(n, 6);

        unordered_set<int> states;
        states.insert((1 << n) - 1); // Initially all ON

        for (int p = 0; p < presses; p++) {
            unordered_set<int> next;

            for (int mask : states) {
                // Button 1: Flip all bulbs
                next.insert(mask ^ ((1 << n) - 1));

                // Button 2: Flip even bulbs
                int even = 0;
                for (int i = 1; i < n; i += 2)
                    even |= (1 << i);
                next.insert(mask ^ even);

                // Button 3: Flip odd bulbs
                int odd = 0;
                for (int i = 0; i < n; i += 2)
                    odd |= (1 << i);
                next.insert(mask ^ odd);

                // Button 4: Flip bulbs at positions 1, 4, 7...
                int three = 0;
                for (int i = 0; i < n; i += 3)
                    three |= (1 << i);
                next.insert(mask ^ three);
            }

            states = next;
        }

        return states.size();
    }
};
