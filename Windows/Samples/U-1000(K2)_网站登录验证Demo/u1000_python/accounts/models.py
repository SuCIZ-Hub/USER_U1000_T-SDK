from django.db import models
from django.contrib.auth.models import User

class UserKeys(models.Model):
    user=models.OneToOneField(User,unique=True)
    key1 = models.IntegerField()
    key2 = models.IntegerField()
    key3 = models.IntegerField()
    key4 = models.IntegerField()

    def __str__(self):
        return 'user {}'.format(self.user.username)