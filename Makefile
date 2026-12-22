CC      = cc
CFLAGS  = -std=c11 -D_POSIX_C_SOURCE=200809L -O2 -Wall -Wextra -Werror
LDLIBS  = -lm

BINS    = describe histogram scatter_plot pair_plot logreg_train logreg_predict
HEADERS = src/dslr.h src/svg.h src/logreg.h

COMMON  = obj/util.o obj/csv_split.o obj/csv_load.o obj/parse_numbers.o \
          obj/parse_houses.o obj/table.o obj/sample.o obj/stats.o \
          obj/stats_compare.o obj/stats_shape.o
SVG     = obj/svg.o obj/svg_util.o obj/svg_histogram.o obj/svg_scatter.o
TRAIN   = obj/model.o obj/train_set.o obj/descent.o obj/optim.o obj/shuffle.o \
          obj/train.o obj/weights.o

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

.PHONY: all clean fclean re
.SECONDARY:
