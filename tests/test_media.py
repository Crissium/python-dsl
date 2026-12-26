import unittest

import dsl


class MediaTest(unittest.TestCase):
    def test_ogg_uses_the_media_tag(self):
        html, files = dsl.to_html(
            "[video]clip.ogg[/video][s]word.ogg[/s]", "/media/", "/", None
        )
        self.assertEqual(files, ["clip.ogg", "word.ogg"])
        self.assertIn('<video class="dsl-video" controls src="/media/clip.ogg">', html)
        self.assertIn('<audio class="dsl-s" controls autoplay src="/media/word.ogg">', html)
