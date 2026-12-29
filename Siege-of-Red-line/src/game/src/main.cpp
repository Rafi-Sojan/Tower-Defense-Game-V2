#include "../include/main-screen.h"
#include <array>
#include <cstdlib>

int main()
{
	constexpr unsigned int frame_count = 12;
	constexpr float frame_duration = 0.2f;
	sf::Image title_strip;
	if (!title_strip.loadFromFile("assets/Background/Title Screen/Moonlit Sky.png")) {
		std::cerr << "Could not load the title screen image.\n";
		return EXIT_FAILURE;
	}

	if (title_strip.getSize().x != SCREEN_WIDTH * frame_count || title_strip.getSize().y != SCREEN_HEIGHT) {
		std::cerr << "The title screen image has unexpected dimensions.\n";
		return EXIT_FAILURE;
	}

	std::array<sf::Texture, frame_count> frames;
	for (unsigned int i = 0; i < frame_count; ++i) {
		if (!frames[i].loadFromImage(title_strip, sf::IntRect(
			static_cast<int>(i * SCREEN_WIDTH), 0, SCREEN_WIDTH, SCREEN_HEIGHT))) {
			std::cerr << "Could not load a title screen frame.\n";
			return EXIT_FAILURE;
		}
	}

	sf::RenderWindow window(sf::VideoMode(960, 540), "Siege of Red Line");
	window.setFramerateLimit(60);
	sf::View view(sf::FloatRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT));
	sf::Sprite background(frames[0]);
	sf::Clock animation_clock;

	auto update_view = [&view, &window](unsigned int width, unsigned int height) {

		if (width == 0 || height == 0) 
			return;

		const float window_ratio = static_cast<float>(width) / height;
		const float image_ratio = static_cast<float>(SCREEN_WIDTH) / SCREEN_HEIGHT;
		if (window_ratio > image_ratio) {
			view.setSize(static_cast<float>(SCREEN_WIDTH), SCREEN_WIDTH / window_ratio);
		} else {
			view.setSize(SCREEN_HEIGHT * window_ratio, static_cast<float>(SCREEN_HEIGHT));
		}
		view.setCenter(SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f);
		window.setView(view);
	};
	update_view(window.getSize().x, window.getSize().y);

	while (window.isOpen()) {
		sf::Event event{};

		while (window.pollEvent(event)) {
			if (event.type == sf::Event::Closed)
				window.close();
			else if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
				window.close();
			else if (event.type == sf::Event::Resized)
				update_view(event.size.width, event.size.height);
		}

		const auto frame = static_cast<unsigned int>(animation_clock.getElapsedTime().asSeconds() / frame_duration) % frame_count;
		background.setTexture(frames[frame], true);
		window.clear(sf::Color::Black);
		window.draw(background);
		window.display();
	}

	return EXIT_SUCCESS;
}
