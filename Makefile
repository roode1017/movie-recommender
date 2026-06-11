CXX      = g++
CXXFLAGS = -std=c++17 -Wall -g -O2 -Iinclude

TARGET = main
OBJDIR = obj
OBJS   = $(OBJDIR)/main.o \
         $(OBJDIR)/Movie.o \
         $(OBJDIR)/User.o \
         $(OBJDIR)/Rating.o \
         $(OBJDIR)/MovieManager.o \
         $(OBJDIR)/UserManager.o \
         $(OBJDIR)/RatingManager.o \
         $(OBJDIR)/SimilarityCalculator.o \
         $(OBJDIR)/Recommender.o

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJDIR):
	mkdir -p $(OBJDIR)

$(OBJDIR)/main.o: src/main.cpp include/Movie.h include/User.h include/MovieManager.h include/UserManager.h include/RatingManager.h include/Recommender.h include/Timer.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR)/Movie.o: src/Movie.cpp include/Movie.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR)/User.o: src/User.cpp include/User.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR)/Rating.o: src/Rating.cpp include/Rating.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR)/MovieManager.o: src/MovieManager.cpp include/MovieManager.h include/Movie.h include/Rating.h include/UserManager.h include/Timer.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR)/UserManager.o: src/UserManager.cpp include/UserManager.h include/User.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR)/RatingManager.o: src/RatingManager.cpp include/RatingManager.h include/Rating.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR)/SimilarityCalculator.o: src/SimilarityCalculator.cpp include/SimilarityCalculator.h include/Movie.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR)/Recommender.o: src/Recommender.cpp include/Recommender.h include/MovieManager.h include/RatingManager.h include/SimilarityCalculator.h include/Timer.h | $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: clean run
