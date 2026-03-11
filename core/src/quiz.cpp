#include "House.h"
#include <vector>

QuizQuestion
makeQuestion(const std::string question,
             const std::vector<std::string> &options,
             const std::vector<std::map<std::string, int>> &skillWeights,
             uint8_t maxSelectableAnswers = 1, bool isFollowing = false,
             const std::vector<std::string> &criteriaToShow = {}) {
  QuizQuestion q;
  q.question = question;
  q.options = options;
  q.skillWeights = skillWeights;
  q.maxSelectableAnswers = maxSelectableAnswers;
  q.isFollowing = isFollowing;
  q.criteriaToShow = criteriaToShow;
  return q;
}

Quiz createPersonalityQuiz() {
  Quiz quiz;
  quiz.name = "Personality assessment";
  quiz.description =
      "Discover your inclinations when it comes to your social "
      "(or asocial) skills, your inclinations to pragmatism and consensus VS "
      "mysticism and magic. From highly social to functional "
      "paranoid to mystic to anchorite.\n"
      "The answers you give will only influence the starting XP you get at "
      "each skill and are not saved separately.";
  quiz.completed = false;

  quiz.questions.push_back(makeQuestion(
      "You are at a social gathering (like a party), and a member of the "
      "preferred sex (if there is one) is displaying interest in you. Your "
      "actions?",
      {"Talk to them normally, after all, it's a social gathering.",
       "Make flirtatious attempts at them, they must know what they are "
       "getting into.",
       "Try to seem trustworthy, and then steal something from them, scam them "
       "out of their money, etc.",
       "Make connections to works of fiction or real history, where a simple "
       "conversation results in you being recruited into a secret agency or a "
       "drug cartel.",
       "Try to seem boring, and when they are no longer looking, hide behind "
       "something and then run away.",
       "Ask for their CIA badge right away",
       "Talk to them, but keeping in mind that it's just a pulsing of "
       "Yaldabaoth's horrible trick, one of the archonic traps, an incarnation "
       "of the fiendish pleroma that we all live in. Some geometries should be "
       "avoided. No more than talks, you have to catch up on your gnosis."},
      {{{"Rhetoric", 2000}, {"Humor", 1500}},
       {{"Sensuality", 3000}, {"Rhetoric", 1400}, {"Humor", 1500}},
       {{"Trickery", 5000},
        {"Rhetoric", 2000},
        {"Mercantilism", 2000},
        {"Stealth", 4000}},
       {{"Reading", 2000},
        {"History", 3000},
        {"Apophenia", 1300},
        {"Survival", 1000}},
       {{"Rhetoric", 1000}, {"Stealth", 5000}},
       {{"History", 3000},
        {"Apophenia", 3000},
        {"Intimidation", 2200},
        {"Rhetoric", 2000},
        {"Strategic Thinking", 1000}},
       {{"Apophenia", 6000},
        {"Mysticism", 5000},
        {"Religion", 4000},
        {"Meditation/prayer", 4000},
        {"Rhetoric", 1000}}},
      3));

  quiz.questions.push_back(makeQuestion(
      "You are walking alone at night, and you see someone "
      "sitting on a porch under one of the house entrances. Who are they?",
      {"Probably just somebody waiting for someone or a homeless person.",
       "Probably they got lost or are in distress, maybe I could help them.",
       "Probably they are up to no good or some crackhead, I should avoid "
       "contact.",
       "How should I know, they could be anything. Real question is - what do "
       "they think of me? Maybe they think that I'm out to get them?? Who is "
       "more dangerous - me or them?",
       "Do they glow in the dark? How closely are they observing me?",
       "They may be a night wanderer. Maybe they don't even know why they are "
       "here anyway. Maybe we could understand eachother.",
       "If I close my eyes for 5 seconds, will I still see them as a blob on "
       "the inside of my eyelids? If not - keep walking. If yes - rethink, "
       "reassess, look at my hands, try to read something on a sign. Either it "
       "is a dream, or they are a sorcerer and I am on the inside border of a "
       "ritual.",
       "I AM AND I ARE ALL WE",
       "I would know real from mind-wrought. I can control mind-wrought.",
       "They are as far from me as anybody else - a different person is a "
       "different world, and it's scary."},
      {{{"Philosophy", 1000}, {"Neatness", 600}},
       {{"Rhetoric", 1600}, {"Leadership", 1200}, {"Medicine", 800}},
       {{"Survival", 3000}, {"Stealth", 2000}, {"Strategic Thinking", 1200}},
       {{"Philosophy", 3000},
        {"Strategic Thinking", 2400},
        {"Intimidation", 1200},
        {"Apophenia", 1600},
        {"Rhetoric", 1200}},
       {{"Investigation", 5000},
        {"Apophenia", 4000},
        {"Strategic Thinking", 2400},
        {"Survival", 2000}},
       {{"Mysticism", 4000},
        {"Meditation/prayer", 3000},
        {"Philosophy", 2000},
        {"Apophenia", 1600}},
       {{"Psychonautics", 6000},
        {"Mysticism", 5000},
        {"Apophenia", 4000},
        {"Investigation", 2000},
        {"Meditation/prayer", 1600}},
       {{"Psychonautics", 8000},
        {"Mysticism", 6000},
        {"Religion", 4000},
        {"Internet loremastery", 5000},
        {"Apophenia", 4000},
        {"Meditation/prayer", 3000},
        {"Gaming", 1600}},
       {{"Tulpamancy", 11000},
        {"Strategic thinking", 2500},
        {"Mysticism", 4000}},
       {{"Philosophy", 4000},
        {"Mysticism", 3000},
        {"Meditation/prayer", 2400},
        {"Apophenia", 1600}}},
      3));

  quiz.questions.push_back(makeQuestion(
      "For how long can you remain comfortable and sane without talking to "
      "anybody (in real life or remotely)?",
      {"1-2 days", "2-5 days", "5-14 days", "up to 1 month", "1-5 months",
       "indefinitely"},
      {{{"Rhetoric", 3000}, {"Leadership", 2000}, {"Humor", 1500}},
       {{"Rhetoric", 2000},
        {"Reading", 800},
        {"Humor", 500},
        {"Gaming", 600},
        {"Film knowledge", 400}},
       {{"Reading", 1600},
        {"Philosophy", 1200},
        {"Gaming", 1000},
        {"Film knowledge", 800},
        {"Internet loremastery", 600}},
       {{"Reading", 2400},
        {"Gaming", 1600},
        {"Philosophy", 2000},
        {"Internet loremastery", 2000},
        {"Film knowledge", 1600},
        {"Mysticism", 800},
        {"Apophenia", 200},
        {"Meditation/prayer", 800}},
       {{"Philosophy", 3000},
        {"Internet loremastery", 2400},
        {"Reading", 2000},
        {"Meditation/prayer", 1600},
        {"Mysticism", 1600},
        {"Apophenia", 1200},
        {"Gaming", 800}},
       {{"Mysticism", 11000},
        {"Apophenia", 9000},
        {"Psychonautics", 8400},
        {"Meditation/prayer", 8400},
        {"Philosophy", 7000},
        {"Religion", 3000}}}));

  quiz.questions.push_back(makeQuestion(
      "You find your diary from 5-10 years ago, or an old conversation with a "
      "friend. Reading it, you realize the person writing it shares your "
      "memories, your life. But their personality, values, and worldview are "
      "completely different from yours now. How do you feel?",

      {"Proud of how much I've grown and changed. I'm a better person now.",
       "Nostalgic. I miss who I was. Things were simpler then.",
       "Embarrassed. I was cringe. I hope nobody ever finds this.",
       "Curious about what caused the shift. What drives change?",
       "Sad. I sold out. That person had principles I've compromised.",
       "Uncomfortable. Take 'me' out of the equation, and what's left? When "
       "I'm talking to a friend of mine, take 'me' and 'them' out, and what's "
       "left then? Who am I talking to?",
       "It's like the one road of Kempo. Draw a line in the sand and say 'Here "
       "it is', or turn your fan to reach the 33rd heaven and hit the nose of "
       "Sakra Devendra, like the giant carp of the Eastern Sea tipping over "
       "with its tail a rain cloud to have the rain pour down.",
       "Validated. The diary proves my current beliefs were always inevitable.",
       "Angry at my past self for wasting time, for not knowing what I know "
       "now.",
       "I'd burn/delete it. It's good data for the alphabet boys to use "
       "against me.",
       "I'd burn/delete it. It's good data for the AIs of the future to remake "
       "me as a simulacrum for infinite torture, that we all know we deserve.",
       "I'd burn/delete it. The past is a trap. The house of the sorcerer is "
       "scarier than the sorcerer.",
       "I'd leave it be. I am who I am now, and everything left behind from "
       "the past is bait for the Archons. I follow in bringing fire and sword "
       "to the world.",
       "I'd cherish it. It's the soul, which you find no more valuable than "
       "seaweed. If not for it, what would exist?",
       "Why would I care for it? It's just a snapshot of what was. I'd even "
       "feel sorry for people that would care for such things."},
      {
          {{"Writing", 2000},
           {"Philosophy", 1500},
           {"Leadership", 1000}}, // Growth mindset

          {{"Reading", 2500},
           {"Philosophy", 2000},
           {"Meditation/prayer", 1500}}, // Nostalgic

          {{"Neatness", 3000},
           {"Trickery", 2000},
           {"Rhetoric", 1500}}, // Cringe/social anxiety

          {{"Investigation", 3000},
           {"Philosophy", 2500},
           {"Writing", 2000},
           {"History", 1500}}, // Analytical

          {{"Philosophy", 3500},
           {"Reading", 2500},
           {"Meditation/prayer", 2000},
           {"Writing", 1500}}, // Regret/idealism lost

          {{"Philosophy", 4500},
           {"Apophenia", 3000},
           {"Psychonautics", 2500},
           {"Mysticism", 2000}}, // Ego dissolution

          {{"Zen", 10000},
           {"Philosophy", 5000},
           {"Meditation/prayer", 4000},
           {"Religion", 3000}}, // Koan/non-dual

          {{"Apophenia", 3000},
           {"Philosophy", 2500},
           {"Religion", 2000},
           {"Mysticism", 1500}}, // Determinism

          {{"Intimidation", 3000},
           {"Strategic Thinking", 2500},
           {"Philosophy", 2000}}, // Self-judgment

          {{"Investigation", 4000},
           {"Apophenia", 3500},
           {"Strategic Thinking", 3000},
           {"Survival", 2000}}, // Glowie paranoia

          {{"Apophenia", 5000},
           {"Psychonautics", 4000},
           {"Philosophy", 3500},
           {"Mysticism", 3000},
           {"Religion", 2000}}, // Roko's Basilisk

          {{"Mysticism", 5000},
           {"Apophenia", 4000},
           {"Philosophy", 3500},
           {"Psychonautics", 3000}}, // Gnostic/temporal trap

          {{"Mysticism", 5000},
           {"Religion", 4000},
           {"Philosophy", 3500},
           {"Meditation/prayer", 3000},
           {"Apophenia", 2500}}, // Gnostic resistance - "fire and sword"

          {{"Mysticism", 4000},
           {"Religion", 3500},
           {"Rhetoric", 2500},
           {"Philosophy", 3000},
           {"Meditation/prayer", 2500},
           {"Humor", 2000},
           {"Writing", 2000},
           {"Reading", 1500}}, // Sufi preservation

          {{"Philosophy", 2500},
           {"Meditation/prayer", 2000},
           {"Neatness", 1500}} // Detached/pragmatic

      },
      3));

  quiz.questions.push_back(makeQuestion(
      "How many languages do you speak at conversational level or better?",
      {"One (native only)", "Two", "Three-Four", "Five-Seven", "Eight-Ten",
       "More than ten"},
      {
          {{}}, // One language = 0 XP (baseline)

          {{"Polyglotism", 10000}, // Two languages = Apprentice threshold
           {"Reading", 1500},
           {"Rhetoric", 1000}},

          {{"Polyglotism", 30000}, // Three-Four = Journeyman threshold
           {"Reading", 3000},
           {"Writing", 2500},
           {"Rhetoric", 2000},
           {"Humor", 1000}}, // Starting to play with linguistic humor

          {{"Polyglotism", 50000}, // Five-Seven = Expert threshold
           {"Reading", 6000},
           {"Writing", 5000},
           {"Rhetoric", 4000},
           {"History", 3000},
           {"Philosophy", 2500},
           {"Humor", 2000}}, // Cross-linguistic wordplay

          {{"Polyglotism", 80000}, // Eight-Ten = high Expert
           {"Reading", 8000},
           {"Writing", 7000},
           {"Rhetoric", 6000},
           {"History", 5000},
           {"Philosophy", 4000},
           {"Memory Palace", 3500},
           {"Humor", 3000}}, // Translingual puns

          {{"Polyglotism", 100000}, // 10+ = Master threshold
           {"Reading", 10000},
           {"Writing", 9000},
           {"Rhetoric", 8000}, // Master persuader across cultures
           {"History", 7000},
           {"Philosophy", 6000},
           {"Memory Palace", 5000},
           {"Humor", 4000}} // Untranslatable jokes master
      }));

  quiz.questions.push_back(makeQuestion(
      "Where do you place yourself on the Leak™ Scale?\n"
      "It should be noted that everything below level 2-3 can be interpreted "
      "as radicalism/cultism or mental illness.\n"
      "The Leak™ - Permeability of the boundary between internal and "
      "external reality, combined with willingness or ability to act on it.\n"
      "Level 0 — No Leak™\n"
      "Internal and external reality remain cleanly separated. Thoughts are "
      "thoughts, reality is reality. Functional, pragmatic, grounded.\n"
      "Example: Someone who lives entirely in consensus reality with no "
      "interest in alternative frameworks, mysticism, or reality-adjacent "
      "experiences.\n"
      "Level 1 — Aesthetic Leak™\n"
      "Internal leaks into expression but remains contained within "
      "media/art/online/remarks or references in conversations. No major "
      "real-world behavioral change.\n"
      "Example: Being into rabbit holes on the internet, different worldviews, "
      "conspiracy theories, philisophies and ideas. Referencing them in "
      "conversations, jokes, maybe posting but taking no real action outside "
      "of artificially produced information.\n"
      "Level 2 — Cognitive/Behavioral Leak™\n"
      "Ideas cross into practice. Reality starts to bend around internal logic."
      " Self-aware, functional, weird but not harmful. Can incarnate into "
      "self-imposed rituals, not really fueled by dogma, hours-to-days-long "
      "periods of altered perception of reality. Daily function maintained.\n"
      "Example: Night-wandering, rituals, periods of "
      "mania/depression/delusional perception fueled by the Leak™, deep "
      "studies of religious/philosophical/mystical/scientific texts, sometimes "
      "resulting in experiencing altered perception but maintaining daily "
      "function.\n"
      "Level 3 — Uncontrollable Leak™\n"
      "The Leak™ becomes autonomous. Cognition genuinely altered, functioning "
      "impaired. Awareness oscillates regardless of intent.\n"
      "Example: Heavy psychedelic user with permanent perceptual distortions "
      "who still may function in society but can no longer fully distinguish "
      "baseline reality.\n"
      "Level 4 — Violent/Terminal Leak™\n"
      "Boundary thin enough that internal reality produces heavy external "
      "change to self or others. Social structures bypassed.\n"
      "Example: Psychotic individual who harms a family member because "
      "internal reality made it feel necessary and logical.\n"
      "Level 5 — Systemic Leak™\n"
      "Internal reality restructures external reality for groups or even "
      "populations. The Leak™ becomes infrastructure.\n"
      "Example: Idi Amin, Hitler — personal psychosis became state policy, "
      "internal reality externally enforced on millions.\n"
      "Level 6 — Total Leak™\n"
      "No boundary remains. Cannot be described; the framework dissolving it "
      "has itself dissolved.\n"
      "Example: [Empty by definition]\n",
      {"Level 0 — No Leak™ / Not ringing any bells",
       "Level 1 — Aesthetic Leak™", "Level 2 — Cognitive/Behavioral Leak™",
       "Level 3 — Uncontrollable Leak™", "Level 4 — Violent/Terminal Leak™",
       "Level 5 — Systemic Leak™", "Level 6 — Total Leak™"},
      {
          {{"Neatness", 2000},
           {"Cooking", 1500},
           {"Athletics", 1500},
           {"Rhetoric", 1000}}, // Level 0: Normie baseline, practical skills

          {{"Visual Arts", 3000},
           {"Writing", 3000},
           {"Internet loremastery", 4000},
           {"Reading", 2500},
           {"Film knowledge", 2000},
           {"Apophenia", 4000}}, // Level 1: Contained expression

          {{"Mysticism", 4000},
           {"Psychonautics", 8000},
           {"Chronesthesia", 5000},
           {"Meditation/prayer", 3000},
           {"Philosophy", 3000},
           {"Apophenia", 15000},
           {"Reading", 2000}}, // Level 2: Functional practice

          {{"Psychonautics", 6000},
           {"Chronesthesia", 15000},
           {"Apophenia", 25000},
           {"Mysticism", 4000},
           {"Substance Use", 8000},
           {"Philosophy", 3000}}, // Level 3: Impaired function

          {{"Apophenia", 40000},
           {"Psychonautics", 6000},
           {"Chronesthesia", 35000},
           {"Mysticism", 5000},
           {"Substance Use", 10000},
           {"Intimidation", 4000}}, // Level 4: Dangerous territory

          {{"Leadership", 10000},
           {"Apophenia", 80000},
           {"Psychonautics", 9000},
           {"Mysticism", 8000},
           {"Rhetoric", 8000},
           {"Intimidation", 7000},
           {"Strategic Thinking",
            6000}}, // Level 5: Reality enforcement on others

          {{"Zen", 100000},
           {"Apophenia", 100000},
           {"Escape", 100000},
           {"Mysticism", 100000},
           {"Psychonautics", 100000}} // Level 6: Framework dissolution
      }));

  quiz.questions.push_back(makeQuestion(
      "Would you rather have unlimited bacon but no more videogames, or games, "
      "unlimited games but no games?",
      {"Unlimited bacon, obviously. I can live without thinking of games.",
       "Unlimited games. Bacon isn't that important.",
       "I need clarification on what 'no games' means in the second option.",
       "The question is intentionally malformed. I refuse to engage.",
       "Unlimited bacon. You should ALWAYS pick bacon.",
       "Unlimited games but no games."},
      {
          {{"Cooking", 2000},
           {"Neatness", 1500},
           {"Survival", 1000}}, // Practical/bacon

          {{"Gaming", 3000}}, // Gamer, but not attentive enough

          {{"Investigation", 2500},
           {"Philosophy", 1200},
           {"Reading", 950}}, // Needs clarity, misses the point

          {{"Philosophy", 200},
           {"Rhetoric", 150},
           {"Strategic Thinking",
            100}}, // Refuses bad-faith question, misses the point completely
                   // and nobody likes it

          {{"Internet loremastery", 4000},
           {"Cooking", 2000},
           {"Apophenia", 1500},
           {"Strategic Thinking", 2000}}, // Practical correct answer

          {{"Internet loremastery", 4000},
           {"Gaming", 4000},
           {"Humor", 3500},
           {"Apophenia", 3300}} // Paradoxical correct answer
      }));

  quiz.questions.push_back(makeQuestion(
      "Imagine you have a friend that, from time to time, likes to pretend "
      "like they are having a seizure. They are not really sick, and they do "
      "it as some kind of a weird joke. At first it's funny, but after "
      "several times, it gets old. Nevertheless, they don't stop. They keep "
      "doing it almost every time you meet. So there are instances, when you "
      "stand in a company, having a conversation, but this guy just lies on "
      "the ground, shaking. Your thoughts?",
      {"I'd tell them directly it's not funny anymore and ask them to stop.",
       "I'd stop inviting them to things. Problem solved.",
       "I'd talk to them privately about what's actually going on. This seems "
       "like a cry for help.",
       "I'd start fake-diagnosing them loudly. 'Oh no, acute technomonkey "
       "syndrome, very serious.'",
       "I'd join them on the ground. If we're playing this game, let's "
       "commit.",
       "I'd join them on the ground. Maybe there is something to it, that I "
       "just don't get. Let's see what happens.",
       "I'd film it every time and compile a supercut to show them how they "
       "look.",
       "I respect the bit. They're testing how long they can maintain a "
       "reality where this is normal.",
       "I'd step over them and keep talking. They want a reaction, so I give "
       "none.",
       "This person is performing a ritual I don't understand. Maybe the "
       "seizure is real in a way I can't perceive. I will not stop them, but "
       "won't join myself. There are some things that, if not understood, are "
       "better to steer clear of."},
      {
          {{"Rhetoric", 3000},
           {"Leadership", 2000},
           {"Intimidation", 1500}}, // Direct confrontation

          {{"Strategic Thinking", 2500},
           {"Neatness", 1500},
           {"Survival", 1000}}, // Boundary-setting/avoidance

          {{"Rhetoric", 3500},
           {"Medicine", 2500},
           {"Psychology", 2500},
           {"Leadership", 1500}}, // Concerned intervention

          {{"Humor", 4000},
           {"Rhetoric", 3000},
           {"Trickery", 2500},
           {"Medicine", 1500}}, // Counter-absurdism

          {{"Humor", 5000},
           {"Dance", 3000},
           {"Trickery", 2500},
           {"Philosophy", 2000}}, // Absurdist commitment

          {{"Psychonautics", 4000},
           {"Philosophy", 3500},
           {"Mysticism", 3000},
           {"Dance", 3000},
           {"Psychology", 2000},
           {"Apophenia", 2500}}, // Experimental openness

          {{"Investigation", 3000},
           {"Visual Arts", 2500},
           {"Strategic Thinking", 2000},
           {"Trickery", 1500}}, // Documentary approach

          {{"Philosophy", 4500},
           {"Humor", 4000},
           {"Apophenia", 3000},
           {"Psychonautics", 2500}}, // Meta-appreciation of bit

          {{"Strategic Thinking", 4000},
           {"Philosophy", 2500},
           {"Stealth", 2000},
           {"Meditation/prayer", 1500}}, // Stoic non-reaction

          {{"Mysticism", 6000},
           {"Apophenia", 5000},
           {"Psychonautics", 4000},
           {"Philosophy", 3500},
           {"Religion", 2500}} // Ritual interpretation
      }));

  quiz.questions.push_back(makeQuestion(
      "Why do some children burn ants with a magnifying glass?",
      {"Curiosity. They're exploring cause and effect.",
       "Cruelty. It's an early sign of conduct disorder.",
       "Boredom. They have nothing better to do.",
       "Power. It's one of the first times they control life and death.",
       "Fascination with transformation. Watching matter change state.",
       "They don't understand the ants are alive in a meaningful way yet.",
       "Because they can. The opportunity presents itself and they take it.",
       "Playing god. Testing the boundaries of their will against reality.",
       "It's a small-scale holocaust. The child is the Demiurge to the ant "
       "colony.",
       "The same reason adults watch execution videos online - witnessing or "
       "even enacting destruction is primal.",
       "They're unconsciously enacting the violence done to them by larger "
       "forces."},
      {
          {{"Applied sciences", 2500},
           {"Investigation", 2000},
           {"Philosophy", 1000},
           {"Psychology", 1200}}, // Scientific curiosity

          {{"Medicine", 2500},
           {"Psychology", 2000},
           {"Investigation", 1500}}, // Clinical/diagnostic

          {{"Philosophy", 1500}, {"Neatness", 1000}}, // Mundane explanation

          {{"Philosophy", 4000},
           {"Strategic Thinking", 3000},
           {"Leadership", 2000},
           {"Intimidation", 1500}}, // Power dynamics

          {{"Applied sciences", 3500},
           {"Philosophy", 3000},
           {"Visual Arts", 2000},
           {"Psychonautics", 1500}}, // Transformation/alchemy

          {{"Psychology", 3500},
           {"Philosophy", 2500},
           {"Medicine", 2000},
           {"Reading", 1500}}, // Developmental psychology

          {{"Philosophy", 3000},
           {"Apophenia", 2000},
           {"Strategic Thinking", 1500}}, // Pragmatic amorality

          {{"Philosophy", 5000},
           {"Mysticism", 3500},
           {"Religion", 3000},
           {"Apophenia", 2500}}, // Theological power

          {{"Mysticism", 6000},
           {"Religion", 5000},
           {"Philosophy", 4500},
           {"Apophenia", 4000}}, // Gnostic/Demiurge interpretation

          {{"Philosophy", 5500},
           {"Apophenia", 4000},
           {"Investigation", 3000},
           {"Psychonautics", 2500}}, // Primal violence recognition

          {{"Philosophy", 6000},
           {"Apophenia", 5000},
           {"Psychonautics", 4000},
           {"Mysticism", 3000}} // Fractal violence/trauma
      },
      2));

  // Telepathy/thought transmission
  quiz.questions.push_back(makeQuestion(
      "Have you ever felt you could communicate with someone without speaking, "
      "or that your thoughts were being transmitted/received across distance?",
      {"No, never experienced this.",
       "Sometimes I feel like I know what someone will say before they say it, "
       "but that's probably just reading body language/context.",
       "Yes, with people I'm very close to - we finish each other's sentences, "
       "seem to share thoughts.",
       "I've had moments where I'm certain I transmitted a thought and the "
       "person responded to it.",
       "This happens regularly with specific people. We have a genuine "
       "connection beyond normal communication.",
       "I can send thoughts deliberately and have verified this works.",
       "My thoughts leak out involuntarily. People respond to things I only "
       "thought."},
      {
          {{}},                                          // No experience
          {{"Investigation", 2000}, {"Rhetoric", 1500}}, // Rationalized
          {{"Rhetoric", 3000},
           {"Apophenia", 2000},
           {"Philosophy", 1500}}, // Close relationships
          {{"Apophenia", 4000},
           {"Mysticism", 3000},
           {"Psychonautics", 2500}}, // Certain episodes
          {{"Mysticism", 5000},
           {"Apophenia", 4500},
           {"Psychonautics", 3500},
           {"Tulpamancy", 2000}}, // Regular occurrence
          {{"Mysticism", 7000},
           {"Psychonautics", 6000},
           {"Apophenia", 5500},
           {"Tulpamancy", 4000}}, // Deliberate control
          {{"Apophenia", 8000},
           {"Psychonautics", 7000},
           {"Mysticism", 6000}} // Involuntary transmission
      }));

  // Symbolic daydreams/visions
  quiz.questions.push_back(makeQuestion(
      "Do you experience vivid symbolic imagery or daydreams that feel more "
      "real or meaningful than regular imagination?",
      {"No, my daydreams are normal wandering thoughts.",
       "Sometimes I have vivid daydreams but I know they're just my "
       "imagination.",
       "I've had a few experiences of unusually vivid imagery that stuck with "
       "me.",
       "I regularly have symbolic visions or dreams that feel like they "
       "contain important messages.",
       "I've had visionary experiences so vivid they changed my entire "
       "worldview or spiritual practice.",
       "These visions come unbidden and have prophetic or revelatory qualities "
       "I can later verify.",
       "The visions are more real than waking life. Consensus reality is the "
       "daydream."},
      {{{}},
       {{"Visual Arts", 2000}, {"Writing", 1500}},
       {{"Visual Arts", 3000}, {"Apophenia", 2500}, {"Philosophy", 2000}},
       {{"Mysticism", 4500},
        {"Apophenia", 4000},
        {"Psychology", 3000},
        {"Visual Arts", 2500}},
       {{"Mysticism", 7000},
        {"Psychonautics", 6000},
        {"Apophenia", 5000},
        {"Philosophy", 4000},
        {"Religion", 3000}},
       {{"Mysticism", 9000},
        {"Chronesthesia", 7000},
        {"Apophenia", 6500},
        {"Psychonautics", 5000}},
       {{"Psychonautics", 10000},
        {"Mysticism", 9000},
        {"Apophenia", 8000},
        {"Philosophy", 6000}}}));

  quiz.questions.push_back(makeQuestion(
      "How often does the world around you feel unreal, dreamlike, or like "
      "you're watching it through a screen?",
      {"Never.", "Rarely, maybe when very tired or stressed.",
       "Occasionally, but it passes quickly and doesn't bother me.",
       "Sometimes for extended periods. It's unsettling but I can function.",
       "Regularly. I've learned to operate in this state.",
       "Most of the time. Baseline reality feels fake or distant.",
       "Constantly. I'm not sure what 'real' is supposed to feel like "
       "anymore."},
      {{{}},
       {{"Psychology", 1500}},
       {{"Psychology", 2500}, {"Psychonautics", 1500}},
       {{"Psychonautics", 4000}, {"Psychology", 3500}, {"Apophenia", 2500}},
       {{"Psychonautics", 6000}, {"Mysticism", 4000}, {"Apophenia", 3500}},
       {{"Psychonautics", 8000},
        {"Apophenia", 7000},
        {"Mysticism", 6000},
        {"Philosophy", 4000}},
       {{"Psychonautics", 10000}, {"Apophenia", 9000}, {"Mysticism", 7000}}}));

  quiz.questions.push_back(makeQuestion(
      "You're looking at yourself in the mirror and for a moment don't "
      "recognize your own face. What just happened?",
      {"Brain glitch from staring too long. Happens to everyone.",
       "I was spacing out. Snapped back to attention.",
       "Weird moment of dissociation. Kind of unsettling.",
       "I saw myself as a stranger would see me. Interesting perspective "
       "shift.",
       "My face is not my own. There's no consensus on how everything looks, "
       "really.",
       "The person in the mirror looked back at me as a separate entity.",
       "My face morphed into someone else's for a second, random or not.",
       "I realized the mirror-me and the real-me aren't the same thing and "
       "never have been."},
      {{{"Psychology", 3000}, {"Medicine", 2000}, {"Neatness", 1000}},

       {{"Meditation/prayer", 2000}, {"Neatness", 1000}},

       {{"Psychology", 4000}, {"Psychonautics", 3000}, {"Philosophy", 2000}},

       {{"Philosophy", 4000},
        {"Psychology", 3500},
        {"Visual Arts", 3000},
        {"Apophenia", 2000}},

       {{"Philosophy", 6000},
        {"Apophenia", 5000},
        {"Psychonautics", 4500},
        {"Mysticism", 3000}},

       {{"Tulpamancy", 7000},
        {"Psychonautics", 6000},
        {"Apophenia", 5000},
        {"Philosophy", 4000}},

       {{"Psychonautics", 8000},
        {"Apophenia", 7000},
        {"Mysticism", 5000},
        {"Substance Use", 4000}},

       {{"Philosophy", 8000},
        {"Psychonautics", 7000},
        {"Tulpamancy", 6000},
        {"Mysticism", 5500},
        {"Apophenia", 5000}}}));
  return quiz;
}

std::vector<Quiz> initializeQuizzes() {
  std::vector<Quiz> quizzes;
  quizzes.push_back(createPersonalityQuiz());

  return quizzes;
}

void applyQuizResults(CharSheet &sheet, const std::vector<Quiz> &quizzes) {
  std::unordered_map<std::string, SkillID> nameToID;
  for (const auto &skill : sheet.skills) {
    nameToID[skill.name] = skill.ID;
  }

  std::unordered_map<SkillID, uint32_t> accumulated;

  for (const auto &quiz : quizzes) {
    for (const auto &question : quiz.questions) {
      for (uint8_t answerIdx : question.selectedAnswers) {

        if (answerIdx >= question.skillWeights.size())
          continue;
        for (const auto &[skillName, xp] : question.skillWeights[answerIdx]) {
          auto it = nameToID.find(skillName);
          if (it == nameToID.end()) {
            if (DEBUG_MODE)
              std::cerr << "[Quiz] Unknown skill name: \"" << skillName
                        << "\"\n";
            continue;
          }
          accumulated[it->second] += static_cast<uint32_t>(xp);
        }
      }
    }
  }
  // Add everything in one go
  for (const auto &[id, xp] : accumulated) {
    sheet.addXP(id, xp);
  }
}
