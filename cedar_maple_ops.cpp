#include "cedar_maple_ops.h"

void compute_motzkin_number() {
    int n = 20;
    std::vector<long long> m(static_cast<std::size_t>(n) + 1, 1);
    for (int k = 2; k <= n; ++k) {
        long long sum = 0;
        for (int i = 0; i <= k - 2; ++i) sum += m[static_cast<std::size_t>(i)] * m[static_cast<std::size_t>(k - 2 - i)];
        m[static_cast<std::size_t>(k)] = m[static_cast<std::size_t>(k - 1)] + sum;
    }
    (void)m[static_cast<std::size_t>(n)];
}

void read_circular_buffer_blocks() {
    const int capacity = 6;
    std::vector<int> ring = {1, 2, 3, 4, 5, 6};
    int tail = 4;
    int consumed_sum = 0;
    std::vector<int> requests = {3, 4, 2, 5};
    for (int want : requests) {
        int got = 0;
        while (got < want && got < capacity) {
            consumed_sum += ring[tail];
            ring[tail] = 0;
            tail = (tail + 1) % capacity;
            got++;
        }
    }
    int result = consumed_sum;
    (void)result;
}

void longest_repeating_char_replacement() {
    std::string s = "AABABBA";
    int k = 1;
    int counts[26] = {0};
    std::size_t left = 0, best = 0;
    int max_freq = 0;
    for (std::size_t right = 0; right < s.size(); ++right) {
        int c = ++counts[s[right] - 'A'];
        if (c > max_freq) max_freq = c;
        while (static_cast<int>(right - left + 1) - max_freq > k) {
            --counts[s[left] - 'A'];
            ++left;
        }
        if (right - left + 1 > best) best = right - left + 1;
    }
    (void)best;
}

void check_banker_safe_state() {
    std::vector<std::vector<int>> allocation = {{0, 1, 0}, {2, 0, 0}, {3, 0, 2}, {2, 1, 1}, {0, 0, 2}};
    std::vector<std::vector<int>> maximum = {{7, 5, 3}, {3, 2, 2}, {9, 0, 2}, {2, 2, 2}, {4, 3, 3}};
    std::vector<int> available = {3, 3, 2};
    std::vector<bool> finished(allocation.size(), false);
    std::vector<int> sequence;
    for (bool progress = true; progress;) {
        progress = false;
        for (std::size_t p = 0; p < allocation.size(); ++p) {
            bool fits = !finished[p];
            for (std::size_t r = 0; fits && r < available.size(); ++r) fits = maximum[p][r] - allocation[p][r] <= available[r];
            if (!fits) continue;
            for (std::size_t r = 0; r < available.size(); ++r) available[r] += allocation[p][r];
            finished[p] = true;
            sequence.push_back(static_cast<int>(p));
            progress = true;
        }
    }
    int result = sequence.size() == allocation.size() ? 1 : 0;
    for (int p : sequence) result = result * 10 + p;
    (void)result;
}

void convert_text_uppercase() {
    std::string text = "Hello, World 42!";
    int changed = 0;
    for (char& c : text) {
        if (c >= 'a' && c <= 'z') {
            c = static_cast<char>(c - 'a' + 'A');
            ++changed;
        }
    }
    (void)changed;
    (void)text;
}

void check_bipartite_coloring() {
    std::vector<std::vector<int>> adj = {
        {0, 1, 0, 1, 0, 0}, {1, 0, 1, 0, 0, 1}, {0, 1, 0, 1, 0, 0}, {1, 0, 1, 0, 1, 0},
        {0, 0, 0, 1, 0, 1}, {0, 1, 0, 0, 1, 0}};
    std::vector<int> color(6, -1); bool bipartite = true;
    for (int start = 0; start < 6 && bipartite; ++start) {
        if (color[start] >= 0) continue;
        std::vector<int> queue = {start};
        color[start] = 0;
        for (std::size_t h = 0; h < queue.size() && bipartite; ++h) {
            int u = queue[h];
            for (int v = 0; v < 6; ++v) {
                if (!adj[u][v]) continue;
                if (color[v] < 0) { color[v] = 1 - color[u]; queue.push_back(v); }
                else if (color[v] == color[u]) bipartite = false;
            }
        }
    }
    int result = bipartite ? 0 : -1;
    for (int c : color) if (bipartite && c == 0) result++;
    (void)result;
}

void dutch_flag_three_way() {
    int colors[10] = {2, 0, 1, 2, 1, 0, 0, 2, 1, 0};
    int low = 0, mid = 0, high = 9;
    while (mid <= high) {
        if (colors[mid] == 0) {
            int t = colors[low]; colors[low] = colors[mid]; colors[mid] = t;
            ++low; ++mid;
        } else if (colors[mid] == 1) {
            ++mid;
        } else {
            int t = colors[high]; colors[high] = colors[mid]; colors[mid] = t;
            --high;
        }
    }
    int zeros = low, twos = 9 - high;
    (void)zeros;
    (void)twos;
}

void test_circle_contains_circle() {
    long long outer[3] = {0, 0, 10};
    long long inners[3][3] = {{1, 1, 3}, {8, 0, 3}, {0, 0, 10}};
    int contained = 0;
    for (int i = 0; i < 3; ++i) {
        long long dx = inners[i][0] - outer[0];
        long long dy = inners[i][1] - outer[1];
        long long gap = outer[2] - inners[i][2];
        if (gap >= 0 && dx * dx + dy * dy <= gap * gap) {
            ++contained;
        }
    }
    int result = contained;
    (void)result;
}

void longest_common_suffix_pair() {
    std::string a = "running", b = "swimming";
    std::size_t ia = a.size(), ib = b.size(), len = 0;
    while (ia > 0 && ib > 0 && a[ia - 1] == b[ib - 1]) {
        --ia;
        --ib;
        ++len;
    }
    std::string suffix = a.substr(a.size() - len);
    (void)suffix;
    (void)len;
}

void count_chebyshev_ring_points() {
    int radius = 3;
    int ring = 0;
    int disk = 0;
    for (int x = -radius; x <= radius; ++x) {
        for (int y = -radius; y <= radius; ++y) {
            int ax = x < 0 ? -x : x;
            int ay = y < 0 ? -y : y;
            int cheb = ax > ay ? ax : ay;
            if (cheb == radius) ++ring;
            ++disk;
        }
    }
    int result = ring * 100 + disk;
    (void)result;
}

void simulate_thermostat_hysteresis() {
    std::vector<int> readings = {18, 19, 21, 23, 24, 22, 20, 19, 17, 20, 22, 25};
    bool heating = true;
    int switches = 0;
    int heated_samples = 0;
    for (int temp : readings) {
        bool before = heating;
        if (heating && temp >= 23) heating = false;
        else if (!heating && temp <= 19) heating = true;
        if (before != heating) switches++;
        if (heating) heated_samples++;
    }
    int result = switches * 100 + heated_samples;
    (void)result;
}

void compute_tetrahedral_number() {
    int n = 18;
    long long tetrahedral = 1LL * n * (n + 1) * (n + 2) / 6;
    long long by_sum = 0;
    for (int k = 1; k <= n; ++k) by_sum += 1LL * k * (k + 1) / 2;
    (void)tetrahedral;
    (void)by_sum;
}

void evaluate_roman_numeral() {
    std::string roman = "MCMXCIV";
    const std::string symbols = "IVXLCDM";
    const int weights[7] = {1, 5, 10, 50, 100, 500, 1000};
    int total = 0, previous = 0;
    for (std::size_t i = roman.size(); i > 0; --i) {
        std::size_t pos = symbols.find(roman[i - 1]);
        int current = weights[pos];
        total += (current < previous) ? -current : current;
        previous = current;
    }
    (void)total;
}

void first_missing_positive() {
    std::vector<int> nums = {3, 4, -1, 1, 7, 2, 2};
    const std::size_t n = nums.size();
    for (std::size_t i = 0; i < n; ++i) {
        int guard = 0;
        while (nums[i] > 0 && nums[i] <= static_cast<int>(n) &&
               nums[static_cast<std::size_t>(nums[i] - 1)] != nums[i] && guard < 50) {
            std::swap(nums[i], nums[static_cast<std::size_t>(nums[i] - 1)]);
            ++guard;
        }
    }
    int missing = static_cast<int>(n) + 1;
    for (std::size_t i = 0; i < n; ++i)
        if (nums[i] != static_cast<int>(i) + 1) { missing = static_cast<int>(i) + 1; break; }
    (void)missing;
}

void compute_twos_complement_checksum() {
    std::vector<unsigned int> bytes = {0x10u, 0x22u, 0xF3u, 0x07u, 0x80u};
    unsigned int sum = 0u;
    for (unsigned int b : bytes) {
        sum = (sum + b) & 0xFFu;
    }
    unsigned int checksum = (0x100u - sum) & 0xFFu;
    unsigned int verify = (sum + checksum) & 0xFFu;
    unsigned int result = checksum + (verify == 0u ? 256u : 0u);
    (void)result;
}

void check_array_sorted_flags() {
    std::vector<std::vector<int>> cases = {{1, 2, 2, 3}, {5, 4, 3}, {9, 7, 7, 2}, {4, 1, 5}};
    int ascending = 0, descending = 0, unsorted = 0;
    for (const auto& c : cases) {
        bool asc = true, desc = true;
        for (std::size_t i = 1; i < c.size(); ++i) {
            if (c[i] < c[i - 1]) asc = false;
            if (c[i] > c[i - 1]) desc = false;
        }
        if (asc) ++ascending;
        if (desc) ++descending;
        if (!asc && !desc) ++unsorted;
    }
    (void)ascending;
    (void)descending;
    (void)unsorted;
}

void insert_interval_into_list() {
    std::vector<std::vector<int>> intervals = {{1, 2}, {3, 5}, {6, 7}, {8, 10}, {12, 16}};
    std::vector<int> fresh = {4, 8};
    std::vector<std::vector<int>> result;
    std::size_t i = 0;
    while (i < intervals.size() && intervals[i][1] < fresh[0]) result.push_back(intervals[i++]);
    while (i < intervals.size() && intervals[i][0] <= fresh[1]) {
        if (intervals[i][0] < fresh[0]) fresh[0] = intervals[i][0];
        if (intervals[i][1] > fresh[1]) fresh[1] = intervals[i][1];
        ++i;
    }
    result.push_back(fresh);
    while (i < intervals.size()) result.push_back(intervals[i++]);
    int span = result.back()[1] - result.front()[0];
    (void)span;
}

void flip_matrix_vertically() {
    std::vector<std::vector<int>> m = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
    std::size_t top = 0, bottom = m.size() - 1;
    while (top < bottom) m[top++].swap(m[bottom--]);
    int diagonal_like = 0;
    for (std::size_t r = 0; r < m.size(); ++r) diagonal_like += m[r][r % m[r].size()] * static_cast<int>(r + 1);
    int result = diagonal_like;
    (void)result;
}

void multiply_sparse_coo_vector() {
    std::vector<int> coo_row = {0, 0, 1, 2, 3, 3};
    std::vector<int> coo_col = {1, 3, 2, 0, 1, 3};
    std::vector<long long> coo_val = {5, 2, -1, 4, 3, 7};
    std::vector<long long> x = {1, 2, 3, 4};
    std::vector<long long> y(4, 0);
    for (std::size_t k = 0; k < coo_val.size(); ++k) y[coo_row[k]] += coo_val[k] * x[coo_col[k]];
    long long result = 0;
    for (std::size_t i = 0; i < y.size(); ++i) result += y[i] * static_cast<long long>(i + 1);
    (void)result;
}

void absolute_diff() {
    int a = 41, b = 90;
    int diff = (a > b) ? (a - b) : (b - a);
    (void)diff;
}

void simulate_sliding_window_maximum_deque() {
    std::vector<int> nums = {1, 3, -1, -3, 5, 3, 6, 7};
    const int k = 3;
    std::vector<int> candidates;
    int sum_of_maxima = 0;
    for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
        while (!candidates.empty() && candidates.front() <= i - k) candidates.erase(candidates.begin());
        while (!candidates.empty() && nums[candidates.back()] <= nums[i]) candidates.pop_back();
        candidates.push_back(i);
        if (i >= k - 1) sum_of_maxima += nums[candidates.front()];
    }
    int result = sum_of_maxima;
    (void)result;
}
