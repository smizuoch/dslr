CC      = cc
CFLAGS  = -std=c11 -D_POSIX_C_SOURCE=200809L -O2 -Wall -Wextra -Werror
LDLIBS  = -lm

BINS    = describe histogram scatter_plot pair_plot logreg_train logreg_predict
HEADERS = src/dslr.h src/svg.h src/logreg.h

COMMON  = obj/util.o obj/csv_split.o obj/csv_load.o obj/parse_numbers.o \
          obj/parse_houses.o obj/table.o obj/sample.o obj/stats.o \
          obj/stats_compare.o obj/stats_shape.o
SVG     = obj/svg.o obj/svg_util.o obj/svg_histogram.o obj/svg_scatter.o \
          obj/svg_axis.o obj/lang.o
TRAIN   = obj/model.o obj/train_set.o obj/descent.o obj/optim.o obj/shuffle.o \
          obj/train.o obj/weights.o

# Settings of the shortcuts, e.g. make train OPTIM=adam
TRAIN_CSV = datasets/dataset_train.csv
TEST_CSV  = datasets/dataset_test.csv
OPTIM     = batch

# "make hist ja": plots in Japanese
ifneq ($(filter ja,$(MAKECMDGOALS)),)
export DSLR_LANG = ja
endif

all: $(BINS)

histogram scatter_plot pair_plot: $(SVG)
logreg_train: $(TRAIN)
logreg_predict: obj/weights.o

$(BINS): %: obj/%.o $(COMMON)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ $(LDLIBS) -o $@

obj/%.o: src/%.c $(HEADERS)
	@mkdir -p obj
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf obj

fclean: clean
	rm -f $(BINS)

re: fclean
	$(MAKE) all

help:
	@echo "make stats      statistics of every course (describe)"
	@echo "make hist       histogram"
	@echo "make scatter    scatter plot"
	@echo "make pair       pair plot"
	@echo "make plots      the three plots"
	@echo "make train      train the models (OPTIM=batch|sgd|minibatch|adam)"
	@echo "make predict    predict the houses, after training if needed"
	@echo "make crossval   5-fold cross-validation (OPTIM=...)"
	@echo "Add ja to see the plots in Japanese: make hist ja"
	@echo "Other files: TRAIN_CSV=... TEST_CSV=..."

stats: describe
	./describe "$(TRAIN_CSV)"

hist: histogram
	./histogram "$(TRAIN_CSV)"

scatter: scatter_plot
	./scatter_plot "$(TRAIN_CSV)"

pair: pair_plot
	./pair_plot "$(TRAIN_CSV)"

plots: hist scatter pair

train: logreg_train
	./logreg_train "$(TRAIN_CSV)" $(OPTIM)

predict: logreg_predict logreg_train
	@test -f weights.csv || ./logreg_train "$(TRAIN_CSV)" $(OPTIM)
	./logreg_predict "$(TEST_CSV)" weights.csv

crossval: logreg_train logreg_predict
	sh tests/crossval.sh "$(TRAIN_CSV)" $(OPTIM)

ja:
	@:

.PHONY: all clean fclean re help stats hist scatter pair plots train predict \
        crossval ja
.SECONDARY:
