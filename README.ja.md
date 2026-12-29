*このプロジェクトは、42のカリキュラムの一環として smizuoch が作成しました。*

[English](README.md)

# dslr: Data Science × Logistic Regression

## 概要

ホグワーツの組分け帽子が壊れてしまいました。このプロジェクトの目的は、その代わりに、
科目の成績から生徒の寮（Gryffindor、Hufflepuff、Ravenclaw、Slytherin）を当てる
分類器を作ることです。

生データの確認から予測までの全工程を、C言語で実装しています。使っているのは
標準Cライブラリ、POSIX、`libm` だけです。

| プログラム | 役割 |
|---|---|
| `describe` | すべての数値特徴量の件数、平均、標準偏差、最小値、四分位数、最大値と、追加の6項目（ボーナス）を表示する |
| `histogram` | 4つの寮で得点分布が均一な科目を示す |
| `scatter_plot` | 最も似ている2つの特徴量を示す |
| `pair_plot` | 特徴量のすべての組み合わせを表示し、学習に使うものを選べるようにする |
| `logreg_train` | one-vs-all のロジスティック回帰を、勾配降下法またはほかの3つの最適化手法（ボーナス）で学習する |
| `logreg_predict` | 新しい生徒の寮を予測する |

統計量の計算、学習、グラフの描画は、すべて自前で実装しています。

## 使い方

### 必要なもの

- Linux、`cc` として使えるC11対応コンパイラ、`make`
- グラフを見るためのSVGビューア（ウェブブラウザなど）
- 課題で配布される `dataset_train.csv` と `dataset_test.csv`。`datasets/` に
  入っています。

### コンパイル

```sh
make          # 6つのプログラムをビルドする
make clean    # オブジェクトファイルを削除する
make fclean   # オブジェクトファイルとプログラムを削除する
make re       # すべてビルドし直す
```

### 実行

```sh
./describe       datasets/dataset_train.csv
./histogram      datasets/dataset_train.csv
./scatter_plot   datasets/dataset_train.csv
./pair_plot      datasets/dataset_train.csv
./logreg_train   datasets/dataset_train.csv
./logreg_predict datasets/dataset_test.csv weights.csv
```

`logreg_train` の第2引数では、最適化手法を `batch`（省略時）、`sgd`、`minibatch`、
`adam` から選べます。

```sh
./logreg_train datasets/dataset_train.csv adam
```

出力ファイルはカレントディレクトリに作られます。グラフのプログラムはそれぞれ
SVGファイル（`histogram.svg`、`scatter_plot.svg`、`pair_plot.svg`）を書き出し、
`xdg-open`（macOSでは `open`）で開きます。ファイルの書き出しだけにしたい場合は
`DSLR_NO_OPEN=1` を、グラフを日本語にしたい場合は `DSLR_LANG=ja` を設定してください。

### ショートカット

必要なものをビルドしてから、`datasets/` のファイルに対して実行します。

```sh
make stats      # describe
make hist       # histogram
make scatter    # scatter_plot
make pair       # pair_plot
make plots      # 3つのグラフすべて
make train      # logreg_train（OPTIM=adam などで手法を指定可）
make predict    # logreg_predict（weights.csv がなければ先に学習）
make crossval   # 5分割交差検証
make help       # ショートカットの一覧
```

`make hist ja` のように `ja` を付けると、グラフが日本語になります。別の場所にある
ファイルは `TRAIN_CSV=` と `TEST_CSV=` で指定できます。

## 実行例

学習では、勾配降下法の前後のコストがモデルごとに表示されます。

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

予測では `houses.csv` が作られます。

```
$> ./logreg_predict datasets/dataset_test.csv weights.csv
400 predictions written to houses.csv
$> head -4 houses.csv
Index,Hogwarts House
0,Hufflepuff
1,Ravenclaw
2,Gryffindor
```

可視化の課題のうち2つの問いには、ターミナルでも答えが表示されます。

```
$> ./histogram datasets/dataset_train.csv | tail -2
Most homogeneous course: Care of Magical Creatures
Plot written to histogram.svg
$> ./scatter_plot datasets/dataset_train.csv
Most similar features: Astronomy / Defense Against the Dark Arts (correlation -1.0000)
Plot written to scatter_plot.svg
```

## アルゴリズムの説明

### 1. データの準備

各特徴量を `x = (得点 - 平均) / 標準偏差` で標準化します。これをしないと、値の範囲が
大きい特徴量が勾配を支配してしまい、すべての特徴量に合う学習率を1つに決められません。
欠けている得点は平均で補います。標準化後は0になるので、予測には影響しません。

### 2. モデル

1つの寮について、生徒がその寮に属する確率を計算します。

```
h(x) = g(theta . x)     ただし     g(z) = 1 / (1 + e^(-z))
```

`theta` は、特徴量ごとの重みとバイアスをまとめたものです。

### 3. 学習

`m` 人の生徒についての交差エントロピーの平均を最小化します。`y` は、生徒がその寮に
属していれば1、そうでなければ0です。

```
J(theta) = -1/m * sum( y * log(h(x)) + (1 - y) * log(1 - h(x)) )
```

偏微分は簡単な形になります。

```
dJ/dtheta_j = 1/m * sum( (h(x) - y) * x_j )
```

バッチ勾配降下法では、すべての重みを0から始めます。毎回、全生徒を使って勾配を計算し、
その逆方向に重みを動かします（`theta_j -= 学習率 * dJ/dtheta_j`）。学習率は0.5で、
これを3000回繰り返します。

### 4. one-vs-all

ロジスティック回帰が答えられるのは「はい」か「いいえ」だけなので、寮ごとに
「この生徒はこの寮か？」を判定するモデルを1つずつ学習します。予測結果は、確率が最も
高い寮です。`g` は単調増加なので、`theta . x` を直接比べても同じ答えになります。

### 5. ほかの最適化手法（ボーナス）

最小化するコストは同じですが、全生徒を見終わる前に重みを動かします。エポック（全生徒を
1周すること）ごとに生徒の順番をシャッフルし、学習率はエポックが進むにつれて下げます。

| 手法 | 1ステップの生徒数 | エポック数 | 最初の学習率 |
|---|---|---|---|
| `batch` | 全員 | 3000 | 0.5（一定） |
| `sgd` | 1 | 50 | 0.05 |
| `minibatch` | 32 | 100 | 0.5 |
| `adam` | 32 | 50 | 0.02 |

- **確率的勾配降下法（SGD）** は、生徒1人ごとに重みを動かします。1歩ごとのぶれは
  大きいものの、計算量はごくわずかです。
- **ミニバッチ勾配降下法** は、32人分の勾配を平均して、ぶれを抑えます。
- **Adam** は、さらに勾配とその2乗の移動平均を保持し、重みごとに歩幅を調整します。

### 6. 追加の統計量（ボーナス）

`describe` は、欠損値の数、分散、範囲、四分位範囲（IQR）、歪度（非対称さ）、尖度（裾の
重さ。正規分布なら0）も表示します。歪度と尖度には、pandas と同じ偏り補正済みの式を
使っています。

## 設計上の判断

- **グラフはSVGを直接書き出す。** 描画ライブラリが不要で、拡大しても粗くならず、
  どのブラウザでも開けます。
- **均一さは、見た目だけでなく数値でも測る。** `histogram` は、寮どうしを
  コルモゴロフ・スミルノフ距離（2つの累積分布の差の最大値）で比べます。平均の比較とは
  違い、ばらつきや形の違いも捉えられます。
- **類似度にはピアソンの相関係数を使う。** `scatter_plot` は、絶対値が最大の組を
  選びます。
- **`Index` は統計の対象にしない。** 数値の列ですが、ただの行番号なので、平均や四分位数を
  求めても生徒については何もわかりません。全特徴量を扱うほかのプログラムでも除いています。
- **3つの特徴量を除外する。** Arithmancy と Care of Magical Creatures は、どの寮でも
  分布がほぼ同じです。Defense Against the Dark Arts は Astronomy と重複しています。
  除外しても正解率は変わらず、モデルが小さくなって説明しやすくなります。
- **重みファイルだけで予測に必要な情報が揃う。** `weights.csv` には、重みと一緒に
  特徴量の名前と、学習データの平均と標準偏差も保存します。そのため、列の順番に関係なく、
  新しい生徒の得点を学習時とまったく同じように標準化できます。
- **コストを数値的に安定した形で計算する。** `log(1 + e^z)` を、オーバーフローも
  `log(0)` も起きない形で計算しています。

## 性能分析

### 正解率

`dataset_train.csv` での5分割交差検証の結果です。どの生徒も、その生徒を学習に
使っていないモデルで予測しています。

| 分割 | 1 | 2 | 3 | 4 | 5 | 合計 |
|---|---|---|---|---|---|---|
| 正解率 | 98.44% | 97.81% | 96.88% | 98.12% | 99.69% | **98.19%** (1571/1600) |

必要な98%は超えていますが、余裕はわずかです。

`dataset_test.csv` での正解率は **99.00%**（396/400）です。評価シートに添付されている
`dataset_truth.csv` と比べた値で、このファイルはリポジトリに含まれていません。

間違えた29人は、学習の弱点というより、データに含まれる例外のようです。成績は予測された
寮に典型的なもので、本来の寮の成績からは大きく離れています。L2正則化、2次の特徴量、
学習回数の変更（300回と20000回）、欠けている Astronomy の得点を
Defense Against the Dark Arts から復元する方法を試しましたが、結果は改善しませんでした。

4つの最適化手法は、交差検証の正解率がどれも98.19%で、コストもほぼ同じです。

### 速度

42のワークステーションで、全データに対して各プログラムを1回実行した時間です。

| プログラム | 時間 |
|---|---|
| `describe`、`histogram`、`scatter_plot`、`logreg_predict` | 10ミリ秒以下 |
| `pair_plot` | 約150ミリ秒 |
| `logreg_train`（`batch`） | 約200ミリ秒 |
| `logreg_train`（`sgd`、`minibatch`、`adam`） | 約25ミリ秒 |

### 信頼性

- 学習は再現できます。同じファイルと同じ手法からは、同じ重みが得られます。
  シャッフルには、シードを固定した乱数生成器を使っています。
- ファイルがない場合や、CSVの行、データセット、重みファイルが不正な場合は、
  エラーメッセージを表示し、0以外の終了ステータスで終了します。

## 苦労した点

- **描画ライブラリがなかった。** gnuplot も、グラフィックス用の開発ライブラリも
  入っていなかったため、SVGで出力することにしました。
- **ペアプロットの点が約25万個ある。** 点ごとにSVG要素を作ると、ファイルが非常に大きく
  なります。そこで、寮ごとに1つのパスにまとめ、両端が丸い長さ0の線で点を描いています。
  ファイルサイズは4MB未満です。
- **欠損値。** 約17%の生徒は、学習に使う得点が1つ以上欠けています。除外するとデータが
  無駄になり、予測時にはそもそも除外できないので、平均で補っています。
- **正解率が合格ラインに近い。** 学習用と検証用に1回分けるだけでは、ばらつきが大きく
  モデルを比較できないため、交差検証を使っています。
- **42の Norm。** 関数は25行までで `for` ループも使えないため、最初の版を小さな
  モジュールに分割し直しました。その前後の出力を比べて、動作が変わっていないことを
  確認しています。

## テスト方針

- **正解率:** `tests/crossval.sh datasets/dataset_train.csv` は、実際のプログラムを使って
  上記の5分割交差検証を行います。第2引数で最適化手法を指定できます。
- **統計量:** `describe` が表示するすべての値を、本物のデータと合成データの両方で、
  Python の `statistics` モジュールの結果と比べました。ボーナスの統計量は、本物の
  データで pandas の結果と比べました。
- **メモリ:** すべてのプログラムを Valgrind で実行し、エラーもリークもありませんでした。
- **エラー処理:** 存在しないファイル、空のファイル、形式が不正なファイル、寮の情報がない
  データセット、誤った重みファイルを手作業で試しました。
- **グラフ:** SVGファイルをブラウザで描画し、目で確認しました。
- **スタイル:** `norminette src` でエラーは出ません。

リポジトリに含まれているのは交差検証のスクリプトだけです。ほかの確認は開発中に行いました。

## 参考資料

- [Logistic regression](https://en.wikipedia.org/wiki/Logistic_regression)、Wikipedia
- [Gradient descent](https://en.wikipedia.org/wiki/Gradient_descent)、Wikipedia
- [Multiclass classification](https://en.wikipedia.org/wiki/Multiclass_classification)、Wikipedia（one-vs-rest）
- [Kolmogorov-Smirnov test](https://en.wikipedia.org/wiki/Kolmogorov%E2%80%93Smirnov_test)、Wikipedia
- [Pearson correlation coefficient](https://en.wikipedia.org/wiki/Pearson_correlation_coefficient)、Wikipedia
- [CS229 lecture notes](https://cs229.stanford.edu/main_notes.pdf)、Stanford University
- [SVG paths](https://developer.mozilla.org/en-US/docs/Web/SVG/Tutorials/SVG_from_scratch/Paths)、MDN

### AIの使用

すべて：計画、コード、テスト、文書の作成に、Claude Code 経由で Claude Opus 5.6
（`claude-opus-5-6`）を使用しました。

モデルカード: [System Card: Claude Opus 5.6 and Sonnet 5.6](https://www.anthropic.com/claude-opus-5-6-system-card)、Anthropic、2026年12月21日
