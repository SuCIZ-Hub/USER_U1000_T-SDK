from django.conf.urls import url
from . import views

urlpatterns = [
    url(r'^$',views.userLogin,name="accounts_login"),
    url(r'^register/',views.register,name="accounts_register"),
    url(r'^getRandom/',views.getRandom,name="get_random"),
]
