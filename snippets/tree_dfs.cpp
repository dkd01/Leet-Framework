// Bottom-up tree DFS shape.
// Return only what the parent can extend.

struct Info {
    int bestArm;
};

Info dfs(TreeNode* node, int& globalAnswer) {
    if (!node) return {0};

    Info left = dfs(node->left, globalAnswer);
    Info right = dfs(node->right, globalAnswer);

    int leftArm = max(0, left.bestArm);
    int rightArm = max(0, right.bestArm);

    globalAnswer = max(globalAnswer, node->val + leftArm + rightArm);
    return {node->val + max(leftArm, rightArm)};
}

