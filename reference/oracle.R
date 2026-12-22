# Independent reference for the pilot's bounded SVO rules.
# Shared lexicon/cues are exported data, not independent annotations.
lower_pilot <- function(x) {
  chartr("ABCDEFGHIJKLMNOPQRSTUVWXYZÁÉÍÓÚÜÑ", "abcdefghijklmnopqrstuvwxyzáéíóúüñ",
         gsub("’", "'", x, fixed = TRUE))
}
scan_pilot <- function(text) {
  text <- lower_pilot(text)
  pat <- "[\\p{L}\\p{N}_][\\p{L}\\p{M}\\p{N}_]*(?:'[\\p{L}\\p{M}\\p{N}_]+)*|[.!?;:\\n]"
  m <- gregexpr(pat, text, perl = TRUE)
  pieces <- regmatches(text, m)[[1]]
  words <- character(); clause <- integer(); k <- 0L
  for (w in pieces) {
    if (grepl("^[.!?;:\\n]$", w, perl = TRUE)) { k <- k + 1L; next }
    words <- c(words, w); clause <- c(clause, k)
  }
  list(words = words, clause = clause)
}
pilot_reference <- function(source, question, lang, entries, cues) {
  e <- entries[entries$lang == lang, , drop = FALSE]
  c <- cues[cues$lang == lang, , drop = FALSE]
  s <- scan_pilot(source); q <- scan_pilot(question)$words
  w <- s$words; n <- length(w)
  pos <- flags <- rep(0L, n); idx <- rep(NA_integer_, n)
  for (i in seq_len(n)) {
    hit <- which(e$form == w[i])
    if (length(hit) == 1L) {
      idx[i] <- hit; pos[i] <- as.integer(e$pos[hit]); flags[i] <- as.integer(e$flags[hit])
    }
  }
  contains <- function(phrase) {
    z <- strsplit(phrase, " ", fixed = TRUE)[[1]]
    if (length(z) > length(q)) return(FALSE)
    any(vapply(seq_len(length(q) - length(z) + 1L), function(i)
      identical(q[i:(i + length(z) - 1L)], z), logical(1)))
  }
  intent <- "undetermined"; best <- -1
  for (i in seq_len(nrow(c))) if (contains(c$phrase[i]) && as.integer(c$priority[i]) > best) {
    intent <- c$intent[i]; best <- as.integer(c$priority[i])
  }
  seek <- function(p, dir) {
    for (d in 1:5) {
      j <- p + dir * d
      if (j < 1 || j > n || s$clause[j] != s$clause[p] ||
          bitwAnd(flags[j], 4L) != 0L || pos[j] == 3L) return(NA_integer_)
      if (pos[j] %in% c(1L, 2L)) return(j)
    }
    NA_integer_
  }
  relations <- character(); unresolved <- 0L
  for (p in seq_len(n)) {
    if (pos[p] != 3L || is.na(idx[p]) || !nzchar(e$relation[idx[p]])) next
    a <- seek(p, -1L); b <- seek(p, 1L)
    if (is.na(a) || is.na(b)) { unresolved <- unresolved + 1L; next }
    neg <- modal <- FALSE
    for (d in seq_len(min(5L, p - 1L))) {
      j <- p - d
      if (s$clause[j] != s$clause[p] || bitwAnd(flags[j], 4L) != 0L || pos[j] == 3L) break
      neg <- neg || bitwAnd(flags[j], 1L) != 0L
      modal <- modal || bitwAnd(flags[j], 2L) != 0L
    }
    relations <- c(relations, paste(e$concept[idx[a]], e$relation[idx[p]], e$concept[idx[b]],
      if (neg) "negative" else "positive", if (modal) "possible" else "asserted", sep = "|"))
  }
  list(intent = intent, relations = paste(relations, collapse = ";"), unresolved = unresolved)
}
