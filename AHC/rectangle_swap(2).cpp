#include <bits/stdc++.h>
using namespace std;

struct Operation
{
    char direction;
    int r;
    int c;
    int h;
    int w;
};

struct HeuristicConfig
{
    // A bulk move is used only when it makes substantial progress.
    static constexpr long long MIN_BULK_GAIN = 8;
    static constexpr int MAX_BULK_ROUNDS = 4;
    static constexpr int MAX_BULK_OPERATIONS = 500;

    // Among vertices that are equally safe to fix, inspect this many exactly.
    // N is only 20, so a slightly wider exact shortlist is still fast and
    // avoids many unlucky same-depth choices.
    static constexpr int FIX_CANDIDATE_SHORTLIST = 10;
};

class Solver
{
  private:
    static constexpr int INF = 1'000'000'000;

    int n;
    int cellCount;
    vector<vector<int>> grid;
    vector<string> verticalWalls;
    vector<string> horizontalWalls;

    vector<vector<int>> graph;
    vector<vector<int>> allPairsDistance;

    // position[card] is the current cell ID of that card.
    vector<int> position;
    vector<Operation> answer;

    // Prefix sums of walls on each row and column.
    vector<vector<int>> rowWallPrefix;
    vector<vector<int>> columnWallPrefix;

    struct ActivePrefix
    {
        vector<vector<int>> rowInactivePrefix;
        vector<vector<int>> columnInactivePrefix;
    };

    int id(int r, int c) const
    {
        return r * n + c;
    }

    pair<int, int> coordinates(int cell) const
    {
        return {cell / n, cell % n};
    }

    void buildGraph()
    {
        graph.assign(cellCount, {});

        auto addEdge = [&](int a, int b)
        {
            graph[a].push_back(b);
            graph[b].push_back(a);
        };

        for (int r = 0; r < n; ++r)
        {
            for (int c = 0; c < n; ++c)
            {
                if (c + 1 < n && verticalWalls[r][c] == '0')
                {
                    addEdge(id(r, c), id(r, c + 1));
                }
                if (r + 1 < n && horizontalWalls[r][c] == '0')
                {
                    addEdge(id(r, c), id(r + 1, c));
                }
            }
        }
    }

    void buildWallPrefixes()
    {
        rowWallPrefix.assign(n, vector<int>(n, 0));
        columnWallPrefix.assign(n, vector<int>(n, 0));

        // rowWallPrefix[r][c] counts vertical walls with column index < c.
        for (int r = 0; r < n; ++r)
        {
            for (int c = 1; c < n; ++c)
            {
                rowWallPrefix[r][c] =
                    rowWallPrefix[r][c - 1] + (verticalWalls[r][c - 1] == '1');
            }
        }

        // columnWallPrefix[c][r] counts horizontal walls with row index < r.
        for (int c = 0; c < n; ++c)
        {
            for (int r = 1; r < n; ++r)
            {
                columnWallPrefix[c][r] =
                    columnWallPrefix[c][r - 1] + (horizontalWalls[r - 1][c] == '1');
            }
        }
    }

    void buildAllPairsDistances()
    {
        allPairsDistance.assign(cellCount, vector<int>(cellCount, INF));

        for (int source = 0; source < cellCount; ++source)
        {
            queue<int> q;
            allPairsDistance[source][source] = 0;
            q.push(source);

            while (!q.empty())
            {
                int current = q.front();
                q.pop();

                for (int next : graph[current])
                {
                    if (allPairsDistance[source][next] == INF)
                    {
                        allPairsDistance[source][next] =
                            allPairsDistance[source][current] + 1;
                        q.push(next);
                    }
                }
            }
        }
    }

    bool rectangleIsWallFree(int r, int c, int h, int w) const
    {
        int bottom = r + h - 1;
        int right = c + w - 1;

        // Walls between horizontally adjacent cells inside the rectangle.
        for (int row = r; row <= bottom; ++row)
        {
            if (rowWallPrefix[row][right] - rowWallPrefix[row][c] != 0)
            {
                return false;
            }
        }

        // Walls between vertically adjacent cells inside the rectangle.
        for (int column = c; column <= right; ++column)
        {
            if (columnWallPrefix[column][bottom] - columnWallPrefix[column][r] != 0)
            {
                return false;
            }
        }

        return true;
    }

    bool operationIsLegal(const Operation &operation) const
    {
        if (operation.r < 0 || operation.c < 0 || operation.h <= 0 || operation.w <= 0)
        {
            return false;
        }
        if (operation.r + operation.h > n || operation.c + operation.w > n)
        {
            return false;
        }
        if (operation.direction == 'V' && operation.h % 2 != 0)
        {
            return false;
        }
        if (operation.direction == 'H' && operation.w % 2 != 0)
        {
            return false;
        }
        if (operation.direction != 'V' && operation.direction != 'H')
        {
            return false;
        }
        return rectangleIsWallFree(
            operation.r, operation.c, operation.h, operation.w);
    }

    int destinationCell(const Operation &operation, int sourceCell) const
    {
        auto [r, c] = coordinates(sourceCell);
        int localR = r - operation.r;
        int localC = c - operation.c;

        if (operation.direction == 'V')
        {
            int half = operation.h / 2;
            localR += (localR < half ? half : -half);
        }
        else
        {
            int half = operation.w / 2;
            localC += (localC < half ? half : -half);
        }

        return id(operation.r + localR, operation.c + localC);
    }

    // ---------------------------------------------------------------------
    // Mathematical evaluation functions.
    // Change only distancePenalty() to experiment with another potential,
    // for example d*d or d*(d+1)/2. The correctness phase does not depend on
    // this formula; it only changes which equally safe operations are favored.
    // ---------------------------------------------------------------------
    long long distancePenalty(int distance) const
    {
        return distance;
    }

    long long cardPenalty(int card, int cell) const
    {
        // Target cell ID of card x is exactly x.
        return distancePenalty(allPairsDistance[cell][card]);
    }

    long long calculatePotential() const
    {
        long long potential = 0;
        for (int cell = 0; cell < cellCount; ++cell)
        {
            auto [r, c] = coordinates(cell);
            potential += cardPenalty(grid[r][c], cell);
        }
        return potential;
    }

    long long evaluateOperationGain(const Operation &operation) const
    {
        long long gain = 0;

        for (int r = operation.r; r < operation.r + operation.h; ++r)
        {
            for (int c = operation.c; c < operation.c + operation.w; ++c)
            {
                int source = id(r, c);
                int destination = destinationCell(operation, source);
                int card = grid[r][c];
                gain += cardPenalty(card, source) - cardPenalty(card, destination);
            }
        }

        return gain;
    }

    void swapCells(int first, int second)
    {
        auto [r1, c1] = coordinates(first);
        auto [r2, c2] = coordinates(second);

        int firstCard = grid[r1][c1];
        int secondCard = grid[r2][c2];
        swap(grid[r1][c1], grid[r2][c2]);
        position[firstCard] = second;
        position[secondCard] = first;
    }

    void applyOperation(const Operation &operation)
    {
        assert(operationIsLegal(operation));

        if (operation.direction == 'V')
        {
            int half = operation.h / 2;
            for (int x = 0; x < half; ++x)
            {
                for (int y = 0; y < operation.w; ++y)
                {
                    swapCells(
                        id(operation.r + x, operation.c + y),
                        id(operation.r + half + x, operation.c + y));
                }
            }
        }
        else
        {
            int half = operation.w / 2;
            for (int x = 0; x < operation.h; ++x)
            {
                for (int y = 0; y < half; ++y)
                {
                    swapCells(
                        id(operation.r + x, operation.c + y),
                        id(operation.r + x, operation.c + half + y));
                }
            }
        }

        answer.push_back(operation);
        assert(answer.size() <= 100'000);
    }

    vector<Operation> generateAllLegalOperations() const
    {
        vector<Operation> operations;

        for (int r = 0; r < n; ++r)
        {
            for (int c = 0; c < n; ++c)
            {
                for (int h = 1; r + h <= n; ++h)
                {
                    for (int w = 1; c + w <= n; ++w)
                    {
                        if (!rectangleIsWallFree(r, c, h, w))
                        {
                            continue;
                        }
                        if (h % 2 == 0)
                        {
                            operations.push_back({'V', r, c, h, w});
                        }
                        if (w % 2 == 0)
                        {
                            operations.push_back({'H', r, c, h, w});
                        }
                    }
                }
            }
        }

        return operations;
    }

    void runBulkHeuristic()
    {
        vector<Operation> candidates = generateAllLegalOperations();
        int bulkOperations = 0;

        for (int round = 0;
             round < HeuristicConfig::MAX_BULK_ROUNDS &&
             bulkOperations < HeuristicConfig::MAX_BULK_OPERATIONS;
             ++round)
        {
            vector<pair<long long, int>> scored;
            scored.reserve(candidates.size());

            for (int i = 0; i < static_cast<int>(candidates.size()); ++i)
            {
                long long gain = evaluateOperationGain(candidates[i]);
                if (gain >= HeuristicConfig::MIN_BULK_GAIN)
                {
                    scored.push_back({gain, i});
                }
            }

            sort(scored.begin(), scored.end(), greater<pair<long long, int>>());
            int operationsBeforeRound = bulkOperations;

            for (auto [oldGain, candidateIndex] : scored)
            {
                (void)oldGain;
                if (bulkOperations >= HeuristicConfig::MAX_BULK_OPERATIONS)
                {
                    break;
                }

                const Operation &operation = candidates[candidateIndex];
                long long currentGain = evaluateOperationGain(operation);
                if (currentGain >= HeuristicConfig::MIN_BULK_GAIN)
                {
                    applyOperation(operation);
                    ++bulkOperations;
                }
            }

            if (bulkOperations == operationsBeforeRound)
            {
                break;
            }
        }
    }

    int chooseGraphCenter() const
    {
        int bestVertex = 0;
        int bestEccentricity = INF;
        long long bestDepthSum = numeric_limits<long long>::max();
        int bestSkippedCardDistance = -1;

        for (int vertex = 0; vertex < cellCount; ++vertex)
        {
            int eccentricity = 0;
            long long depthSum = 0;
            for (int other = 0; other < cellCount; ++other)
            {
                eccentricity = max(eccentricity, allPairsDistance[vertex][other]);
                depthSum += allPairsDistance[vertex][other];
            }

            int skippedCardDistance = allPairsDistance[position[vertex]][vertex];
            if (eccentricity < bestEccentricity ||
                (eccentricity == bestEccentricity &&
                 (depthSum < bestDepthSum ||
                  (depthSum == bestDepthSum &&
                   skippedCardDistance > bestSkippedCardDistance))))
            {
                bestEccentricity = eccentricity;
                bestDepthSum = depthSum;
                bestSkippedCardDistance = skippedCardDistance;
                bestVertex = vertex;
            }
        }

        return bestVertex;
    }

    vector<vector<int>> buildDepthBuckets(int root) const
    {
        vector<int> depth(cellCount, -1);
        queue<int> q;
        depth[root] = 0;
        q.push(root);
        int maximumDepth = 0;

        while (!q.empty())
        {
            int current = q.front();
            q.pop();

            for (int next : graph[current])
            {
                if (depth[next] == -1)
                {
                    depth[next] = depth[current] + 1;
                    maximumDepth = max(maximumDepth, depth[next]);
                    q.push(next);
                }
            }
        }

        vector<vector<int>> buckets(maximumDepth + 1);
        for (int vertex = 0; vertex < cellCount; ++vertex)
        {
            assert(depth[vertex] != -1);
            buckets[depth[vertex]].push_back(vertex);
        }
        return buckets;
    }

    ActivePrefix buildActivePrefix(const vector<char> &active) const
    {
        ActivePrefix prefix;
        prefix.rowInactivePrefix.assign(n, vector<int>(n + 1, 0));
        prefix.columnInactivePrefix.assign(n, vector<int>(n + 1, 0));

        for (int r = 0; r < n; ++r)
        {
            for (int c = 0; c < n; ++c)
            {
                prefix.rowInactivePrefix[r][c + 1] =
                    prefix.rowInactivePrefix[r][c] + !active[id(r, c)];
            }
        }

        for (int c = 0; c < n; ++c)
        {
            for (int r = 0; r < n; ++r)
            {
                prefix.columnInactivePrefix[c][r + 1] =
                    prefix.columnInactivePrefix[c][r] + !active[id(r, c)];
            }
        }

        return prefix;
    }

    bool horizontalSegmentIsUsable(
        int r, int start, int length, const ActivePrefix &activePrefix) const
    {
        if (start < 0 || start + length > n)
        {
            return false;
        }

        int inactive = activePrefix.rowInactivePrefix[r][start + length] -
                       activePrefix.rowInactivePrefix[r][start];
        if (inactive != 0)
        {
            return false;
        }

        int lastCell = start + length - 1;
        int walls = rowWallPrefix[r][lastCell] - rowWallPrefix[r][start];
        return walls == 0;
    }

    bool verticalSegmentIsUsable(
        int c, int start, int length, const ActivePrefix &activePrefix) const
    {
        if (start < 0 || start + length > n)
        {
            return false;
        }

        int inactive = activePrefix.columnInactivePrefix[c][start + length] -
                       activePrefix.columnInactivePrefix[c][start];
        if (inactive != 0)
        {
            return false;
        }

        int lastCell = start + length - 1;
        int walls = columnWallPrefix[c][lastCell] - columnWallPrefix[c][start];
        return walls == 0;
    }

    template <class Callback>
    void enumerateBlockMoves(
        int source, const ActivePrefix &activePrefix, Callback callback) const
    {
        auto [r, c] = coordinates(source);

        // Horizontal half-swaps. The selected card moves exactly d columns.
        for (int d = 1; 2 * d <= n; ++d)
        {
            if (c + d < n)
            {
                for (int offset = 0; offset < d; ++offset)
                {
                    int start = c - offset;
                    if (horizontalSegmentIsUsable(r, start, 2 * d, activePrefix))
                    {
                        callback(id(r, c + d), Operation{'H', r, start, 1, 2 * d});
                    }
                }
            }

            if (c - d >= 0)
            {
                int smallerColumn = c - d;
                for (int offset = 0; offset < d; ++offset)
                {
                    int start = smallerColumn - offset;
                    if (horizontalSegmentIsUsable(r, start, 2 * d, activePrefix))
                    {
                        callback(id(r, c - d), Operation{'H', r, start, 1, 2 * d});
                    }
                }
            }
        }

        // Vertical half-swaps. The selected card moves exactly d rows.
        for (int d = 1; 2 * d <= n; ++d)
        {
            if (r + d < n)
            {
                for (int offset = 0; offset < d; ++offset)
                {
                    int start = r - offset;
                    if (verticalSegmentIsUsable(c, start, 2 * d, activePrefix))
                    {
                        callback(id(r + d, c), Operation{'V', start, c, 2 * d, 1});
                    }
                }
            }

            if (r - d >= 0)
            {
                int smallerRow = r - d;
                for (int offset = 0; offset < d; ++offset)
                {
                    int start = smallerRow - offset;
                    if (verticalSegmentIsUsable(c, start, 2 * d, activePrefix))
                    {
                        callback(id(r - d, c), Operation{'V', start, c, 2 * d, 1});
                    }
                }
            }
        }
    }

    long long horizontalRowGain(int row, int left, int width) const
    {
        long long gain = 0;
        int half = width / 2;
        for (int offset = 0; offset < width; ++offset)
        {
            int sourceColumn = left + offset;
            int destinationColumn =
                left + offset + (offset < half ? half : -half);
            int card = grid[row][sourceColumn];
            gain += cardPenalty(card, id(row, sourceColumn)) -
                    cardPenalty(card, id(row, destinationColumn));
        }
        return gain;
    }

    long long verticalColumnGain(int column, int top, int height) const
    {
        long long gain = 0;
        int half = height / 2;
        for (int offset = 0; offset < height; ++offset)
        {
            int sourceRow = top + offset;
            int destinationRow = top + offset + (offset < half ? half : -half);
            int card = grid[sourceRow][column];
            gain += cardPenalty(card, id(sourceRow, column)) -
                    cardPenalty(card, id(destinationRow, column));
        }
        return gain;
    }

    vector<Operation> expandedOperationVariants(
        const Operation &base, const ActivePrefix &activePrefix) const
    {
        Operation bestOperation = base;
        long long bestGain = evaluateOperationGain(base);
        int bestArea = base.h * base.w;

        if (base.direction == 'H')
        {
            // The horizontal movement of every selected card is unchanged if
            // the one-row rectangle is expanded to more rows.
            int top = base.r;
            int bottom = base.r;
            int left = base.c;
            int right = base.c + base.w - 1;

            while (top > 0)
            {
                int newRow = top - 1;
                int inactive =
                    activePrefix.rowInactivePrefix[newRow][right + 1] -
                    activePrefix.rowInactivePrefix[newRow][left];
                int verticalWallCount =
                    rowWallPrefix[newRow][right] - rowWallPrefix[newRow][left];

                bool boundaryIsFree = true;
                for (int c = left; c <= right; ++c)
                {
                    if (horizontalWalls[newRow][c] == '1')
                    {
                        boundaryIsFree = false;
                        break;
                    }
                }

                if (inactive != 0 || verticalWallCount != 0 || !boundaryIsFree)
                {
                    break;
                }
                --top;
            }

            while (bottom + 1 < n)
            {
                int newRow = bottom + 1;
                int inactive =
                    activePrefix.rowInactivePrefix[newRow][right + 1] -
                    activePrefix.rowInactivePrefix[newRow][left];
                int verticalWallCount =
                    rowWallPrefix[newRow][right] - rowWallPrefix[newRow][left];

                bool boundaryIsFree = true;
                for (int c = left; c <= right; ++c)
                {
                    if (horizontalWalls[bottom][c] == '1')
                    {
                        boundaryIsFree = false;
                        break;
                    }
                }

                if (inactive != 0 || verticalWallCount != 0 || !boundaryIsFree)
                {
                    break;
                }
                ++bottom;
            }

            vector<long long> rowGain(bottom - top + 1, 0);
            for (int row = top; row <= bottom; ++row)
            {
                rowGain[row - top] = horizontalRowGain(row, left, base.w);
            }

            vector<long long> prefix(rowGain.size() + 1, 0);
            for (int i = 0; i < static_cast<int>(rowGain.size()); ++i)
            {
                prefix[i + 1] = prefix[i] + rowGain[i];
            }

            for (int candidateTop = top; candidateTop <= base.r; ++candidateTop)
            {
                for (int candidateBottom = base.r;
                     candidateBottom <= bottom;
                     ++candidateBottom)
                {
                    long long gain =
                        prefix[candidateBottom - top + 1] -
                        prefix[candidateTop - top];
                    int area = (candidateBottom - candidateTop + 1) * base.w;
                    if (gain > bestGain || (gain == bestGain && area < bestArea))
                    {
                        bestGain = gain;
                        bestArea = area;
                        bestOperation =
                            {'H',
                             candidateTop,
                             base.c,
                             candidateBottom - candidateTop + 1,
                             base.w};
                    }
                }
            }
        }
        else
        {
            // Likewise, a vertical movement can safely be expanded to columns.
            int top = base.r;
            int bottom = base.r + base.h - 1;
            int left = base.c;
            int right = base.c;

            while (left > 0)
            {
                int newColumn = left - 1;
                int inactive =
                    activePrefix.columnInactivePrefix[newColumn][bottom + 1] -
                    activePrefix.columnInactivePrefix[newColumn][top];
                int horizontalWallCount =
                    columnWallPrefix[newColumn][bottom] -
                    columnWallPrefix[newColumn][top];

                bool boundaryIsFree = true;
                for (int r = top; r <= bottom; ++r)
                {
                    if (verticalWalls[r][newColumn] == '1')
                    {
                        boundaryIsFree = false;
                        break;
                    }
                }

                if (inactive != 0 || horizontalWallCount != 0 || !boundaryIsFree)
                {
                    break;
                }
                --left;
            }

            while (right + 1 < n)
            {
                int newColumn = right + 1;
                int inactive =
                    activePrefix.columnInactivePrefix[newColumn][bottom + 1] -
                    activePrefix.columnInactivePrefix[newColumn][top];
                int horizontalWallCount =
                    columnWallPrefix[newColumn][bottom] -
                    columnWallPrefix[newColumn][top];

                bool boundaryIsFree = true;
                for (int r = top; r <= bottom; ++r)
                {
                    if (verticalWalls[r][right] == '1')
                    {
                        boundaryIsFree = false;
                        break;
                    }
                }

                if (inactive != 0 || horizontalWallCount != 0 || !boundaryIsFree)
                {
                    break;
                }
                ++right;
            }

            vector<long long> columnGain(right - left + 1, 0);
            for (int column = left; column <= right; ++column)
            {
                columnGain[column - left] =
                    verticalColumnGain(column, top, base.h);
            }

            vector<long long> prefix(columnGain.size() + 1, 0);
            for (int i = 0; i < static_cast<int>(columnGain.size()); ++i)
            {
                prefix[i + 1] = prefix[i] + columnGain[i];
            }

            for (int candidateLeft = left; candidateLeft <= base.c; ++candidateLeft)
            {
                for (int candidateRight = base.c;
                     candidateRight <= right;
                     ++candidateRight)
                {
                    long long gain =
                        prefix[candidateRight - left + 1] -
                        prefix[candidateLeft - left];
                    int area = base.h * (candidateRight - candidateLeft + 1);
                    if (gain > bestGain || (gain == bestGain && area < bestArea))
                    {
                        bestGain = gain;
                        bestArea = area;
                        bestOperation =
                            {'V',
                             base.r,
                             candidateLeft,
                             base.h,
                             candidateRight - candidateLeft + 1};
                    }
                }
            }
        }

        return {bestOperation};
    }

    vector<int> calculateBlockMoveDistances(
        int target, const ActivePrefix &activePrefix) const
    {
        vector<int> moveDistance(cellCount, -1);
        queue<int> q;
        moveDistance[target] = 0;
        q.push(target);

        while (!q.empty())
        {
            int current = q.front();
            q.pop();

            enumerateBlockMoves(
                current,
                activePrefix,
                [&](int next, const Operation &)
                {
                    if (moveDistance[next] == -1)
                    {
                        moveDistance[next] = moveDistance[current] + 1;
                        q.push(next);
                    }
                });
        }

        return moveDistance;
    }

    void routeTargetCard(
        int target,
        const ActivePrefix &activePrefix,
        const vector<int> &moveDistance)
    {
        while (position[target] != target)
        {
            int source = position[target];
            int currentDistance = moveDistance[source];
            assert(currentDistance > 0);

            bool found = false;
            long long bestGain = numeric_limits<long long>::min();
            int bestArea = INF;
            int bestDestination = -1;
            Operation bestOperation{};

            enumerateBlockMoves(
                source,
                activePrefix,
                [&](int destination, const Operation &baseOperation)
                {
                    if (moveDistance[destination] != currentDistance - 1)
                    {
                        return;
                    }

                    for (const Operation &operation :
                         expandedOperationVariants(baseOperation, activePrefix))
                    {
                        long long gain = evaluateOperationGain(operation);
                        int area = operation.h * operation.w;
                        if (!found || gain > bestGain ||
                            (gain == bestGain && area < bestArea))
                        {
                            found = true;
                            bestGain = gain;
                            bestArea = area;
                            bestDestination = destination;
                            bestOperation = operation;
                        }
                    }
                });

            assert(found);
            applyOperation(bestOperation);
            assert(position[target] == bestDestination);
        }
    }

    void runGuaranteedFinisher()
    {
        int root = chooseGraphCenter();
        vector<vector<int>> depthBuckets = buildDepthBuckets(root);
        vector<char> active(cellCount, true);

        for (int depth = static_cast<int>(depthBuckets.size()) - 1;
             depth >= 1;
             --depth)
        {
            vector<int> &remaining = depthBuckets[depth];

            while (!remaining.empty())
            {
                ActivePrefix activePrefix = buildActivePrefix(active);

                vector<int> indices(remaining.size());
                iota(indices.begin(), indices.end(), 0);
                sort(
                    indices.begin(),
                    indices.end(),
                    [&](int leftIndex, int rightIndex)
                    {
                        int left = remaining[leftIndex];
                        int right = remaining[rightIndex];
                        int leftEstimate = allPairsDistance[position[left]][left];
                        int rightEstimate = allPairsDistance[position[right]][right];
                        if (leftEstimate != rightEstimate)
                        {
                            return leftEstimate < rightEstimate;
                        }
                        return graph[left].size() < graph[right].size();
                    });

                int shortlistSize = min(
                    static_cast<int>(indices.size()),
                    HeuristicConfig::FIX_CANDIDATE_SHORTLIST);

                int chosenRemainingIndex = -1;
                int chosenMoveCount = INF;
                int chosenGraphEstimate = INF;
                vector<int> chosenMoveDistance;

                for (int i = 0; i < shortlistSize; ++i)
                {
                    int remainingIndex = indices[i];
                    int vertex = remaining[remainingIndex];
                    vector<int> moveDistance =
                        calculateBlockMoveDistances(vertex, activePrefix);
                    int source = position[vertex];
                    assert(moveDistance[source] != -1);

                    int exactMoves = moveDistance[source];
                    int graphEstimate = allPairsDistance[source][vertex];
                    if (exactMoves < chosenMoveCount ||
                        (exactMoves == chosenMoveCount && graphEstimate < chosenGraphEstimate))
                    {
                        chosenRemainingIndex = remainingIndex;
                        chosenMoveCount = exactMoves;
                        chosenGraphEstimate = graphEstimate;
                        chosenMoveDistance = move(moveDistance);
                    }
                }

                assert(chosenRemainingIndex != -1);
                int vertex = remaining[chosenRemainingIndex];
                routeTargetCard(vertex, activePrefix, chosenMoveDistance);
                assert(position[vertex] == vertex);

                active[vertex] = false;
                remaining[chosenRemainingIndex] = remaining.back();
                remaining.pop_back();
            }
        }

        // Every other card is fixed, so the root card is forced to be correct.
        assert(position[root] == root);
    }

    bool isSolved() const
    {
        for (int cell = 0; cell < cellCount; ++cell)
        {
            auto [r, c] = coordinates(cell);
            if (grid[r][c] != cell)
            {
                return false;
            }
        }
        return true;
    }

  public:
    void readInput()
    {
        cin >> n;
        cellCount = n * n;

        grid.assign(n, vector<int>(n));
        position.assign(cellCount, -1);

        for (int r = 0; r < n; ++r)
        {
            for (int c = 0; c < n; ++c)
            {
                cin >> grid[r][c];
                position[grid[r][c]] = id(r, c);
            }
        }

        verticalWalls.resize(n);
        horizontalWalls.resize(n - 1);
        for (string &row : verticalWalls)
        {
            cin >> row;
        }
        for (string &row : horizontalWalls)
        {
            cin >> row;
        }

        buildGraph();
        buildWallPrefixes();
        buildAllPairsDistances();
    }

    void solve()
    {
        runBulkHeuristic();
        runGuaranteedFinisher();

        assert(isSolved());
        assert(answer.size() <= 100'000);
    }

    void printAnswer() const
    {
        for (const Operation &operation : answer)
        {
            cout << operation.direction << ' '
                 << operation.r << ' '
                 << operation.c << ' '
                 << operation.h << ' '
                 << operation.w << '\n';
        }
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Solver solver;
    solver.readInput();
    solver.solve();
    solver.printAnswer();
}
