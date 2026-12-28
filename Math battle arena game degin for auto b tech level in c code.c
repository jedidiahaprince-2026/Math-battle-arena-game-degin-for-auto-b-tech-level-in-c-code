#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_HEALTH 100
#define INPUT_SIZE 128


typedef struct {
	char prompt[INPUT_SIZE];
	double answer;
	double tolerance;
} Question;

static void clear_input(void) {
	int c;
	while ((c = getchar()) != '\n' && c != EOF) { }
}

static int read_int(const char *prompt, int low, int high) {
	char line[INPUT_SIZE];
	int value;
	for (;;) {
		printf("%s", prompt);
		if (!fgets(line, sizeof line, stdin)) return low;
		if (sscanf(line, "%d", &value) == 1 && value >= low && value <= high)
			return value;
		printf("Enter a whole number from %d to %d.\n", low, high);
	}
}

static double read_double(const char *prompt) {
	char line[INPUT_SIZE];
	double value;
	for (;;) {
		printf("%s", prompt);
		if (!fgets(line, sizeof line, stdin)) return 0.0;
		if (sscanf(line, "%lf", &value) == 1) return value;
		puts("Please enter a numeric answer.");
	}
}

static int random_between(int low, int high) {
	return low + rand() % (high - low + 1);
}

static Question make_question(int round) {
	Question q;
	int type = random_between(1, 4);
	int a, b, c;

	/* Later rounds add larger coefficients and more challenging problems. */
	int scale = 3 + round * 2;
	if (scale > 25) scale = 25;

	switch (type) {
		case 1: { /* Algebra: solve a linear equation. */
			int x = random_between(-scale, scale);
			int m = random_between(2, 8);
			int k = random_between(-scale, scale);
			int rhs = m * x + k;
			snprintf(q.prompt, sizeof q.prompt,
					 "Solve for x: %d*x %+d = %d", m, k, rhs);
			q.answer = x;
			q.tolerance = 0.001;
			break;
		}
		case 2: { /* Calculus: derivative of ax^2 + bx + c at x. */
			a = random_between(1, scale);
			b = random_between(-scale, scale);
			c = random_between(-5, 5);
			int x = random_between(-5, 5);
			snprintf(q.prompt, sizeof q.prompt,
					 "For f(x) = %dx^2 %+dx %+d, find f'(%d)", a, b, c, x);
			q.answer = 2.0 * a * x + b;
			q.tolerance = 0.001;
			break;
		}
		case 3: { /* Definite integral of a linear function. */
			a = random_between(-scale, scale);
			b = random_between(-scale, scale);
			int lo = random_between(0, 3);
			int hi = lo + random_between(1, 4);
			snprintf(q.prompt, sizeof q.prompt,
					 "Evaluate integral from %d to %d of (%dx %+d) dx",
					 lo, hi, a, b);
			q.answer = (double)a * (hi * hi - lo * lo) / 2.0
					 + (double)b * (hi - lo);
			q.tolerance = 0.011;
			break;
		}
		default: { /* Trigonometry: use the common exact angles. */
			static const int angles[] = {0, 30, 45, 60, 90};
			static const double sines[] = {0.0, 0.5, 0.7071067812, 0.8660254038, 1.0};
			int index = random_between(0, 4);
			snprintf(q.prompt, sizeof q.prompt,
					 "Find sin(%d degrees) (decimal answer)", angles[index]);
			q.answer = sines[index];
			q.tolerance = 0.015;
			break;
		}
	}
	return q;
}

static void print_status(int player_health, int enemy_health, int round, int score) {
	printf("\nRound %d | You: %d HP | Arena rival: %d HP | Score: %d\n",
		   round, player_health, enemy_health, score);
}

static void show_rules(void) {
	puts("\n=== HOW TO PLAY ===");
	puts("Answer each math challenge to attack the arena rival.");
	puts("Correct answers deal damage; incorrect answers cost you health.");
	puts("Questions cover algebra, derivatives, definite integrals, and trigonometry.");
	puts("Defeat the rival before your health reaches zero to win.\n");
}

static void play_game(void) {
	int player_health = MAX_HEALTH;
	int enemy_health = MAX_HEALTH;
	int round = 1;
	int score = 0;

	puts("\nThe arena gates open. A rival steps forward!");
	while (player_health > 0 && enemy_health > 0) {
		Question q = make_question(round);
		print_status(player_health, enemy_health, round, score);
		printf("CHALLENGE: %s\n", q.prompt);
		double answer = read_double("Your answer: ");

		if (answer >= q.answer - q.tolerance && answer <= q.answer + q.tolerance) {
			int damage = 18 + (round % 3) * 4;
			enemy_health -= damage;
			if (enemy_health < 0) enemy_health = 0;
			score += 100 + round * 10;
			printf("Correct! You deal %d damage.\n", damage);
		} else {
			int damage = 14 + (round % 3) * 3;
			player_health -= damage;
			if (player_health < 0) player_health = 0;
			printf("Not quite. The correct answer is %.3f. You take %d damage.\n",
				   q.answer, damage);
		}
		round++;
	}

	if (player_health > 0) {
		puts("\n*** VICTORY! You are the Math Battle Arena champion! ***");
		printf("Final score: %d | Rounds survived: %d\n", score, round - 1);
	} else {
		puts("\nThe rival wins this match. Train your math skills and try again!");
		printf("Final score: %d\n", score);
	}
}

int main(void) {
	srand((unsigned int)time(NULL));
	puts("====================================");
	puts("       MATH BATTLE ARENA");
	puts("====================================");

	for (;;) {
		puts("\n1. Start battle\n2. How to play\n3. Exit");
		int choice = read_int("Choose an option: ", 1, 3);
		if (choice == 1) play_game();
		else if (choice == 2) show_rules();
		else {
			puts("Thanks for playing!");
			break;
		}
	}
	return 0;
}
