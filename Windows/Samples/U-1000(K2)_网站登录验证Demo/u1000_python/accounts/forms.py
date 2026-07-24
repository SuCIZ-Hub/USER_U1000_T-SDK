from django import forms
from django.contrib.auth.models import User
from .models import UserKeys
class LoginForm(forms.Form):
    username=forms.CharField()
    password=forms.CharField(widget=forms.PasswordInput)
    randlock32=forms.CharField(widget=forms.HiddenInput)

class RegForm(forms.ModelForm):
    password=forms.CharField(label="Password",widget=forms.PasswordInput)
    password2=forms.CharField(label="Confirm Password",widget=forms.PasswordInput)
    class Meta:
        model=User
        fields=("username",)
    def clean_password2(self):
        cd=self.cleaned_data
        if cd['password']!=cd['password2']:
            raise forms.ValidationError("passwords do not match.")
        return cd['password2']
class KeysForm(forms.ModelForm):
    class Meta:
        model=UserKeys
        fields=("key1","key2","key3","key4")