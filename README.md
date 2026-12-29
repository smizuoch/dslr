*This project has been created as part of the 42 curriculum by smizuoch.*

[日本語](README.ja.md)

# dslr: Data Science × Logistic Regression

## Description

The Sorting Hat of Hogwarts is broken. The goal of this project is to replace
it with a classifier that guesses a student's house (Gryffindor, Hufflepuff,
Ravenclaw or Slytherin) from their course scores.

The project covers the whole path from raw data to predictions, in C, using
only the standard C library, POSIX and `libm`:

| Program | Purpose |
|---|---|
| `describe` | Prints count, mean, std, min, quartiles, max and six more statistics (bonus) of every numerical feature |
| `histogram` | Shows which course has the same score distribution in all four houses |
| `scatter_plot` | Shows the two most similar features |
| `pair_plot` | Shows every pair of features, to choose the ones worth training on |
| `logreg_train` | Trains a one-vs-all logistic regression with gradient descent, or one of three other optimizers (bonus) |
| `logreg_predict` | Predicts the house of new students |

The statistics, the training and the plots are all implemented by hand.

## Instructions

### Requirements

- Linux, a C11 compiler available as `cc`, and `make`
- An SVG viewer, such as a web browser, to look at the plots
- `dataset_train.csv` and `dataset_test.csv`, provided with the subject and
  included in `datasets/`

### Compilation

```sh
make          # build the six programs
make clean    # remove the object files
make fclean   # remove the object files and the programs
make re       # rebuild everything
```

### Execution

```sh
./describe       datasets/dataset_train.csv
./histogram      datasets/dataset_train.csv
./scatter_plot   datasets/dataset_train.csv
./pair_plot      datasets/dataset_train.csv
./logreg_train   datasets/dataset_train.csv
./logreg_predict datasets/dataset_test.csv weights.csv
```

`logreg_train` accepts an optional second argument, the optimizer: `batch`
(default), `sgd`, `minibatch` or `adam`.

```sh
./logreg_train datasets/dataset_train.csv adam
```

Output files are written in the current directory. Each plot program writes an
SVG file (`histogram.svg`, `scatter_plot.svg`, `pair_plot.svg`) and opens it
with `xdg-open` (`open` on macOS). Set `DSLR_NO_OPEN=1` to only write the file,
and `DSLR_LANG=ja` to get the plots in Japanese.

### Shortcuts

These build what they need, then run it on the files in `datasets/`:

```sh
make stats      # describe
make hist       # histogram
make scatter    # scatter_plot
make pair       # pair_plot
make plots      # the three plots
make train      # logreg_train, with an optional OPTIM=adam
make predict    # logreg_predict, after training if there is no weights.csv
make crossval   # 5-fold cross-validation
make help       # list the shortcuts
```

Add `ja` to see the plots in Japanese, for example `make hist ja`. Use
`TRAIN_CSV=` and `TEST_CSV=` for files stored elsewhere.

## Example usage

Training prints the cost of each model before and after gradient descent:

```
$> ./logreg_train datasets/dataset_train.csv
1600 students, 10 features, optimizer: batch
  Gryffindor   cost 0.6931 -> 0.0436
  Hufflepuff   cost 0.6931 -> 0.0595
  Ravenclaw    cost 0.6931 -> 0.0686
  Slytherin    cost 0.6931 -> 0.0473
Accuracy on the training data: 98.19%
Weights written to weights.csv
```

Prediction writes `houses.csv`:

```
$> ./logreg_predict datasets/dataset_test.csv weights.csv
400 predictions written to houses.csv
$> head -4 houses.csv
Index,Hogwarts House
0,Hufflepuff
1,Ravenclaw
2,Gryffindor
```

The two visualization questions are also answered in the terminal:

```
$> ./histogram datasets/dataset_train.csv | tail -2
Most homogeneous course: Care of Magical Creatures
Plot written to histogram.svg
$> ./scatter_plot datasets/dataset_train.csv
Most similar features: Astronomy / Defense Against the Dark Arts (correlation -1.0000)
Plot written to scatter_plot.svg
```

## Algorithm explanation

### 1. Preparing the data

Each feature is standardized: `x = (score - mean) / std`. Without this, features
with a large range would dominate the gradient, and no single learning rate
would suit them all. A missing score is replaced by the mean, which is 0 after
standardization, so it has no effect on the prediction.

### 2. The model

For one house, the model computes the probability that a student belongs to it:

```
h(x) = g(theta . x)     with     g(z) = 1 / (1 + e^(-z))
```

`theta` holds one weight per feature, plus a bias.

### 3. Training

The weights minimize the average cross-entropy over the `m` students, where `y`
is 1 if the student is in the house and 0 otherwise:

```
J(theta) = -1/m * sum( y * log(h(x)) + (1 - y) * log(1 - h(x)) )
```

Its partial derivatives are simple:

```
dJ/dtheta_j = 1/m * sum( (h(x) - y) * x_j )
```

Batch gradient descent starts with every weight at 0. At each step it computes
the gradient over all the students, then moves against it:
`theta_j -= learning_rate * dJ/dtheta_j`. It runs for 3000 steps with a learning
rate of 0.5.

### 4. One-vs-all

Logistic regression only answers yes or no, so one model is trained per house
("is this student in this house?"). The prediction is the house with the highest
probability. As `g` is increasing, comparing `theta . x` directly gives the same
answer.

### 5. Other optimizers (bonus)

They minimize the same cost, but do not wait to see all the students before
moving the weights. The students are shuffled before each epoch (one pass over
all of them), and the learning rate decreases from one epoch to the next.

| Optimizer | Students per step | Epochs | Initial learning rate |
|---|---|---|---|
| `batch` | all | 3000 | 0.5 (constant) |
| `sgd` | 1 | 50 | 0.05 |
| `minibatch` | 32 | 100 | 0.5 |
| `adam` | 32 | 50 | 0.02 |

- **Stochastic gradient descent** moves after every student. The steps are
  noisy but very cheap.
- **Mini-batch gradient descent** averages the gradient over 32 students, which
  reduces the noise.
- **Adam** also keeps moving averages of the gradient and of its square, and
  uses them to adapt the step size to each weight.

### 6. Additional statistics (bonus)

`describe` also prints the number of missing values, the variance, the range,
the interquartile range (IQR), the skewness (asymmetry) and the excess kurtosis
(weight of the tails, 0 for a normal distribution). The last two use the same
bias-corrected formulas as pandas.

## Design decisions

- **SVG plots written by hand.** They need no plotting library, stay sharp when
  zoomed in, and open in any browser.
- **Homogeneity is measured, not only drawn.** `histogram` compares houses with
  the Kolmogorov-Smirnov distance, the largest gap between two cumulative
  distributions. Unlike a comparison of means, it also sees differences in
  spread and shape.
- **Similarity is the Pearson correlation.** `scatter_plot` keeps the pair with
  the largest absolute value.
- **`Index` is not described.** It is a numeric column, but only a row number: its
  mean or quartiles say nothing about the students. The programs that use every
  feature skip it.
- **Three features are left out.** Arithmancy and Care of Magical Creatures have
  nearly the same distribution in every house. Defense Against the Dark Arts
  duplicates Astronomy. Removing them does not change the accuracy, but gives a
  smaller model that is easier to explain.
- **The weights file is self-contained.** `weights.csv` stores the feature names
  and the training mean and std next to the weights. New students are therefore
  scaled exactly like the training data, whatever the column order.
- **Numerically stable cost.** The cost uses `log(1 + e^z)` in a form that
  neither overflows nor computes `log(0)`.

## Performance analysis

### Accuracy

5-fold cross-validation on `dataset_train.csv`, where every student is predicted
by a model that never saw them:

| Fold | 1 | 2 | 3 | 4 | 5 | Total |
|---|---|---|---|---|---|---|
| Accuracy | 98.44% | 97.81% | 96.88% | 98.12% | 99.69% | **98.19%** (1571/1600) |

This is above the required 98%, but by a small margin.

On `dataset_test.csv`, the accuracy is **99.00%** (396/400), measured against
`dataset_truth.csv`. That file is attached to the evaluation sheet and is not in
this repository.

The 29 errors look like exceptions in the data rather than a weakness of the
training: these students have scores typical of the predicted house and far from
those of their own. L2 regularization, quadratic features, 300 or 20000 steps,
and recovering missing Astronomy scores from Defense Against the Dark Arts did
not improve the result.

All four optimizers reach the same cross-validation accuracy, 98.19%, and
almost the same cost.

### Speed

One run of each program on the full dataset, on a 42 workstation:

| Program | Time |
|---|---|
| `describe`, `histogram`, `scatter_plot`, `logreg_predict` | 10 ms or less |
| `pair_plot` | about 150 ms |
| `logreg_train` with `batch` | about 200 ms |
| `logreg_train` with `sgd`, `minibatch` or `adam` | about 25 ms |

### Reliability

- Training is reproducible: the same file and optimizer give the same weights.
  The shuffling uses a generator with a fixed seed.
- Missing files, malformed CSV lines, unusable datasets and invalid weights
  files stop the program with an error message and a non-zero exit status.

## Challenges faced

- **No plotting library was available.** Neither gnuplot nor any development
  library for graphics was installed, hence the SVG output.
- **The pair plot has about 250,000 points.** One SVG element per point would
  make a very large file. Each house is drawn as a single path instead, where a
  point is a zero-length line with round ends. The file is under 4 MB.
- **Missing values.** About 17% of the students lack at least one of the scores
  used for training. Dropping them would waste data, and is impossible when
  predicting, so missing scores are replaced by the mean.
- **The accuracy is close to the limit.** A single train/validation split was
  too noisy to compare models, so cross-validation is used instead.
- **The 42 Norm.** It limits functions to 25 lines and forbids `for` loops, so
  the first version was restructured into small modules. The outputs before and
  after were compared to check that the behavior had not changed.

## Testing strategy

- **Accuracy:** `tests/crossval.sh datasets/dataset_train.csv` runs the 5-fold
  cross-validation above with the real programs. An optimizer can be given as a
  second argument.
- **Statistics:** every value printed by `describe` was compared with Python's
  `statistics` module, on the real dataset and on a synthetic one. The bonus
  statistics were compared with pandas on the real dataset.
- **Memory:** all programs ran under Valgrind without any error or leak.
- **Error handling:** missing, empty and malformed files, a dataset without
  houses, and a wrong weights file were tried by hand.
- **Plots:** the SVG files were rendered in a browser and checked by eye.
- **Style:** `norminette src` reports no error.

Only the cross-validation script is in the repository; the other checks were run
during development.

## Resources

- [Logistic regression](https://en.wikipedia.org/wiki/Logistic_regression), Wikipedia
- [Gradient descent](https://en.wikipedia.org/wiki/Gradient_descent), Wikipedia
- [Multiclass classification](https://en.wikipedia.org/wiki/Multiclass_classification), Wikipedia (one-vs-rest)
- [Kolmogorov-Smirnov test](https://en.wikipedia.org/wiki/Kolmogorov%E2%80%93Smirnov_test), Wikipedia
- [Pearson correlation coefficient](https://en.wikipedia.org/wiki/Pearson_correlation_coefficient), Wikipedia
- [CS229 lecture notes](https://cs229.stanford.edu/main_notes.pdf), Stanford University
- [SVG paths](https://developer.mozilla.org/en-US/docs/Web/SVG/Tutorials/SVG_from_scratch/Paths), MDN

### Use of AI

All: planning, code, testing and documentation, with Claude Opus 5.6
(`claude-opus-5-6`) through Claude Code.

Model card: [System Card: Claude Opus 5.6 and Sonnet 5.6](https://www.anthropic.com/claude-opus-5-6-system-card), Anthropic, December 21, 2026
