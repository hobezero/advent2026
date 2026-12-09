#ifndef AOC_PANIC_H
#define AOC_PANIC_H

#ifdef AOC_PANIC_IMPL
#	include <stdarg.h>
#	include <stdio.h>
#	include <stdlib.h>
#endif

typedef struct {
	const char* expr;
	const char* file_name;
	const char* func_name;
	int line;
} TerminationRequest;

// @todo TODO: Set printf attributes (GCC extension)
void handle_panic(const TerminationRequest* ctx, const char* fmt, ...);

#define PANIC() \
	handle_panic(&(TerminationRequest){ \
		.expr = NULL, \
		.file_name = __FILE__, \
		.func_name = __func__, \
		.line = __LINE__ \
	}, NULL)

#define PANIC_MSG(msg) \
	handle_panic(&(TerminationRequest){ \
		.expr = NULL, \
		.file_name = __FILE__, \
		.func_name = __func__, \
		.line = __LINE__ \
	}, "%s", msg)

#define PANIC_FMT(fmt, ...) \
	handle_panic(&(TerminationRequest){ \
		.expr = NULL, \
		.file_name = __FILE__, \
		.func_name = __func__, \
		.line = __LINE__ \
	}, fmt, __VA_ARGS__)

#define PANIC_CHECK(e) \
	((e) ? (void)0 : handle_panic(&(TerminationRequest){ \
		.expr = #e, \
		.file_name = __FILE__, \
		.func_name = __func__, \
		.line = __LINE__ \
	}, NULL))

#define PANIC_CHECK_MSG(e, msg) \
	((e) ? (void)0 : handle_panic(&(TerminationRequest){ \
		.expr = #e, \
		.file_name = __FILE__, \
		.func_name = __func__, \
		.line = __LINE__ \
	}, "%s", msg))

#define PANIC_CHECK_FMT(e, fmt, ...) \
	((e) ? (void)0 : handle_panic(&(TerminationRequest){ \
		.expr = #e, \
		.file_name = __FILE__, \
		.func_name = __func__, \
		.line = __LINE__ \
	}, fmt, __VA_ARGS__))

#ifdef AOC_PANIC_IMPL

void handle_panic(const TerminationRequest* ctx, const char* fmt, ...) {
	FILE* out = stderr;
	va_list fmt_args;
	va_start(fmt_args, fmt);

	fprintf(out, "PANIC!");

	if (ctx) {
		if (ctx->expr)
			fprintf(out, " Condition '%s' failed", ctx->expr);

		if (fmt) {
			// TODO: Utilize fputs
			if (ctx->expr)
				fprintf(out, ":");
			fprintf(out, " \"");
			vfprintf(out, fmt, fmt_args);
			fprintf(out, "\"");
		}

		fprintf(out, " %s '%s", ctx->expr || fmt ? "at" : "At", ctx->file_name
			? ctx->file_name : "(unknown)");

		if (ctx->line > 0)
			fprintf(out, ":%d", ctx->line);

		fprintf(out, "' in function '%s'\n", ctx->func_name ? ctx->func_name : "(unknown)");

		fflush(out);
	}
	va_end(fmt_args);

	abort();
}

#endif // AOC_PANIC_IMPL

#endif // include guard
