# Naive Bayes Text Classifier

An implementation of a Naive Bayes classifier for text categorization, built on a custom Binary Search Tree and Map. Course project for EECS 280 (University of Michigan).

## Project Structure

| File                         | Description                                    |
| ---------------------------- | ---------------------------------------------- |
| `main.cpp`                   | Classifier implementation and entry point      |
| `BinarySearchTree.h`         | Templated BST implementation                   |
| `Map.h`                      | Ordered map built on top of `BinarySearchTree` |
| `csvstream.h`                | CSV parsing utility (provided)                 |
| `TreePrint.h`                | BST visualization utility (provided)           |
| `unit_test_framework.h`      | Unit testing framework (provided)              |
| `BinarySearchTree_tests.cpp` | Custom BST unit tests                          |
| `*_public_test.cpp`          | Public test suites                             |
| `*_compile_check.cpp`        | Compile-check stubs                            |

## Building and Testing

Requires a C++11-compatible compiler (e.g. `g++`).

```bash
# Build and run all tests
make

# Clean build artifacts
make clean

# Run style checks
make style
```

The test suite trains the classifier on the provided CSV datasets and diffs output against expected `.out.correct` files.

## Usage

```
./main.exe <train.csv> <test.csv> [--debug]
```

- `train.csv` — labeled training data with `tag` and `content` columns
- `test.csv` — unlabeled posts to classify
- `--debug` — print training data details and classifier parameters

### Example

```bash
./main.exe train_small.csv test_small.csv
./main.exe train_small.csv test_small.csv --debug
./main.exe w16_projects_exam.csv sp16_projects_exam.csv
./main.exe w14-f15_instructor_student.csv w16_instructor_student.csv
```

## Algorithm

The classifier uses the **Multinomial Naive Bayes** model:

$$\hat{y} = \arg\max_{C} \left( \ln P(C) + \sum_{w \in \text{post}} \ln P(w \mid C) \right)$$

where $P(C)$ is the prior probability of class $C$ and $P(w \mid C)$ is the likelihood of word $w$ given class $C$, both estimated from the training corpus.

## Is This Machine Learning?

Yes. This project uses **supervised machine learning**.

The training CSV contains examples where each post already has a known label (`tag`) and text content (`content`). During training, the classifier learns statistical patterns from those labeled examples:

- how often each label appears
- which words appear with each label
- how strongly a word is associated with a label

Those learned counts are then converted into probabilities. When a new post is evaluated, the classifier does not use hand-written rules like "if the post contains this word, choose this label." Instead, it scores each possible label based on what it learned from the training data and picks the label with the highest score.

In practical terms, the learning process is:

1. Read labeled training examples.
2. Count label frequencies to estimate class priors.
3. Count word occurrences within each label to estimate word likelihoods.
4. Use those learned values to score unseen posts.

This is still machine learning even though it is not a neural network. Naive Bayes is a **classical ML algorithm**: simple, fast, interpretable, and commonly used for introductory text classification tasks such as spam filtering, topic labeling, and sentiment-style classification.

## How Prediction Works

For each candidate label, the classifier computes:

- a **prior** term: how common that label was in the training data
- a **likelihood** term: how compatible the words in the new post are with that label

It adds these values in log-space and selects the label with the highest total score. Using logarithms avoids numerical underflow and turns repeated probability multiplication into addition.

Conceptually:

- if a label was common in training, it starts with a stronger prior
- if the post contains words strongly associated with that label, its score increases
- the label with the best overall statistical fit wins

## Why It Counts As Learning

If you replace the training data, the classifier's behavior changes because its parameters are learned from the new dataset. That is the key distinction between a machine learning system and a fixed rule-based program.

For example, if the word `exam` appears mostly in one label in the training set, the classifier will learn that association. If a different dataset makes `exam` common in another label, the classifier will adapt automatically without changing the source code.
